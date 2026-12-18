// SPDX-License-Identifier: GPL-3.0-only
// Modified 2026-12-14. Configurable pool client for merged-mining VerusHash 2.3 jobs.
#include <arpa/inet.h>
#include <poll.h>
#include <netdb.h>
#include <chrono>
#include <cerrno>
#include <climits>
#include <jansson.h>
#include <string>
#include <algorithm>
#include <ctime>
#include <thread>
#include <pthread.h>
#include <signal.h>
#include <mutex>
#include <condition_variable>
#include <set>
#include <memory>
#include "donation.h"
#include "hash.inc"
using std::string;
using byte_t = unsigned char;

static string hexstr(const byte_t *p,int n) {
    string s;
    const char *digits="0123456789abcdef";
    while(n--) { s+=digits[*p>>4]; s+=digits[*p++&15]; }
    return s;
}
static int sensor(const char *path) {
    FILE *f=fopen(path,"r");
    if(!f) return -1;
    int value=-1;
    if(fscanf(f,"%d",&value)!=1) value=-1;
    fclose(f);
    return value;
}
static int self_test() {
    alignas(16) __m128i key[616];
    alignas(16) byte_t half[64], digest[32], nonce[15]={};
    byte_t init=0, aggregate[32]={}, block[1487]={};
    uint32_t a[32], b[32];
    block[0]=4;
    block[140]=0xfd; block[141]=0x40; block[142]=5;
    block[143]=9; block[148]=1;
    for(int i=215;i<424;i++) block[i]=(i*17+3)&255;
    VerusHashHalf(half,block,sizeof block);
    for(uint32_t i=0;i<1024;i++) {
        memcpy(nonce+11,&i,4);
        Verus2hash(digest,half,nonce,key,&init,a,b,key+552,key+584,9);
        if(!i && hexstr(digest,32)!="21a551c933fce66c436e2fbb808df835a379c6a9b555bc1e0e1c58f144dd235d") return 14;
        for(int j=0;j<32;j++) aggregate[j]^=digest[j];
    }
    if(hexstr(aggregate,32)!="eae02c1ee724ff7f894cd7db3d3f9a9f76a48569a7f305a38378722976739492") return 14;
    puts("PASS  VerusHash 2.3  |  version 9  |  1024 offline hashes");
    return 0;
}
using Clock = std::chrono::steady_clock;
using Guard = std::lock_guard<std::mutex>;
static constexpr unsigned batch_size = 512;
static constexpr int User = 0, Developer = 1;

struct Hit { string digest, suffix; };
struct Job {
    alignas(16) byte_t half[64]{}, nonce[15]{}, target[32]{};
    unsigned long long generation = 0;
};
struct Lane {
    Job job;
    bool ready = false;
    std::vector<Hit> hits;
    unsigned long long hashes = 0, accepted = 0, rejected = 0;
};
static Lane lanes[2];
static std::mutex lock;
static std::condition_variable ready;
static donation::Scheduler scheduler;
static int required;
static unsigned rate;
static sockaddr_in endpoint;

static const char *label(int index) { return index == User ? "user" : "developer"; }

static string field(json_t *a, int i) {
    auto item = json_array_get(a,i);
    return json_is_string(item) ? json_string_value(item) : "";
}
static bool decode(byte_t *out, const string &s, size_t n) {
    if (s.size()!=2*n || s.find_first_not_of("0123456789abcdefABCDEF")!=string::npos)
        return false;
    for(size_t i=0;i<n;i++) out[i]=strtoul(s.substr(i*2,2).c_str(),nullptr,16);
    return true;
}

// A session owns its entire Stratum state. A share never crosses sockets.
struct Session {
    int index;
    string account;
    int fd = -1, next = 10;
    FILE *in = nullptr;
    Job job;
    string id, ntime, solution;
    bool subscribed = false, authorized = false, have_target = false;
    std::set<int> pending;

    Session(int i, const string &a):index(i), account(a) {}
    ~Session() {
        if(in) fclose(in);
        else if(fd>=0) close(fd);
    }
    bool usable() const { return subscribed && authorized && have_target && !id.empty(); }
    bool request(int number, const char *method, json_t *params) {
        auto msg=json_pack("{s:i,s:s,s:o}","id",number,"method",method,"params",params);
        if(!msg) return false;
        char *line=json_dumps(msg,JSON_COMPACT);
        json_decref(msg);
        if(!line) return false;
        string wire=string(line)+"\n";
        free(line);
        size_t pos=0;
        while(pos<wire.size()) {
            ssize_t sent=send(fd,wire.data()+pos,wire.size()-pos,0);
            if(sent<0 && errno==EINTR) continue;
            if(sent<=0) return false;
            pos+=sent;
        }
        return true;
    }
    int receive() {
        char line[16384];
        if(!fgets(line,sizeof line,in)) return 7;
        if(!strchr(line,'\n')) return 8;
        std::unique_ptr<json_t,decltype(&json_decref)> msg(
            json_loads(line,JSON_REJECT_DUPLICATES,nullptr),json_decref);
        if(!json_is_object(msg.get())) return 8;
        auto result=json_object_get(msg.get(),"result"),p=json_object_get(msg.get(),"params");
        auto number=json_integer_value(json_object_get(msg.get(),"id"));
        auto m=json_string_value(json_object_get(msg.get(),"method"));
        string method=m?m:"";
        if(number==1) {
            if(subscribed || !decode(job.nonce,field(result,1),4)) return 10;
            uint32_t salt=uint32_t(Clock::now().time_since_epoch().count()) ^ getpid();
            memcpy(job.nonce+4,&salt,4);
            job.nonce[9]=index;
            subscribed=true;
        } else if(number==2) {
            if(!json_is_true(result)) return 9;
            if(authorized) return 8;
            authorized=true;
            printf("[%s] authorized\n",label(index));
        } else if(number>=10) {
            if(number<next && pending.erase(int(number))) {
                bool ok=json_is_true(result);
                {
                    Guard guard(lock);
                    if(ok) ++lanes[index].accepted;
                    else ++lanes[index].rejected;
                }
                printf("[%s] %s %lld\n",label(index),ok?"accepted":"rejected",(long long)number);
            }
            return 0;
        } else if(method=="mining.set_target") {
            if(!decode(job.target,field(p,0),32)) return 4;
            have_target=true;
        } else if(method=="mining.notify") {
            id=field(p,0); ntime=field(p,5);
            string sol=field(p,8);
            if(!subscribed || id.empty() || id.size()>128 || sol.size()<144 ||
               sol.size()>2688 || sol.size()%2) return 10;
            sol.resize(2688,'0');
            byte_t block[1487]={};
            auto bytes=block+140;
            if(!decode(bytes,"fd4005"+sol,1347) || !decode(block,field(p,1),4) ||
               !decode(block+100,ntime,4)) return 4;
            if(bytes[3]!=9 || bytes[4] || bytes[5] || bytes[6] || !bytes[8]) return 11;
            solution=hexstr(bytes,1332);
            memset(block+151,0,64);
            VerusHashHalf(job.half,block,sizeof block);
            printf("[%s] VerusHash 2.3 job\n",label(index));
        } else return 0;
        if(usable()) {
            Guard guard(lock);
            auto &lane=lanes[index];
            job.generation=lane.job.generation+1;
            lane.job=job;
            lane.ready=true;
            lane.hits.clear();
            ready.notify_all();
        }
        return 0;
    }
    int serve(const sockaddr_in &addr) {
        fd=socket(AF_INET,SOCK_STREAM,0);
        if(fd<0) return 2;
        timeval limit{30,0};
        setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&limit,sizeof limit);
        setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&limit,sizeof limit);
        if(connect(fd,(const sockaddr*)&addr,sizeof addr)) return 2;
        in=fdopen(fd,"r");
        if(!in) return 2;
        setbuf(in,nullptr);
        if(!request(1,"mining.subscribe",json_pack("[s]","verushash-arm32/" APP_VERSION)) ||
           !request(2,"mining.authorize",json_pack("[s,s]",account.c_str(),"x"))) return 5;
        pollfd poller{fd,POLLIN,0};
        auto received=Clock::now();
        std::vector<Hit> hits;
        for(;;) {
            int status=poll(&poller,1,usable()?10:90000);
            if(status<0 && errno==EINTR) continue;
            if(status<0 || (!usable() && !status)) return 6;
            if(Clock::now()-received>std::chrono::seconds(180)) return 13;
            if(status) {
                int code=receive();
                if(code) return code;
                received=Clock::now();
                continue;
            }
            hits.clear();
            {
                Guard guard(lock);
                hits.swap(lanes[index].hits);
            }
            for(auto &hit:hits) {
                if(pending.size()>=512 || next==INT_MAX) return 5;
                printf("[%s] submit %d %s\n",label(index),next,hit.digest.c_str());
                if(!request(next,"mining.submit",json_pack("[s,s,s,s,s]",account.c_str(),
                    id.c_str(),ntime.c_str(),string(56,'0').c_str(),(solution+hit.suffix).c_str())))
                    return 5;
                pending.insert(next++);
            }
        }
    }
};

[[noreturn]] static void stop(int code) {
    fprintf(stderr,"Stopped (code %d). See README troubleshooting.\n",code);
    _exit(code);
}

static void primary(string host,string port,string account) {
    addrinfo hints{}, *list=nullptr;
    hints.ai_family=AF_INET;
    hints.ai_socktype=SOCK_STREAM;
    hints.ai_flags=AI_NUMERICSERV;
    if(getaddrinfo(host.c_str(),port.c_str(),&hints,&list)!=0) stop(2);
    for(auto a=list;a;a=a->ai_next) {
        endpoint=*(sockaddr_in*)a->ai_addr;
        int code=Session(required,account).serve(endpoint);
        if(code!=2) stop(code);
    }
    freeaddrinfo(list);
    stop(2);
}

static void optional_donation() {
    for(;;) {
        int code=Session(Developer,donation::address).serve(endpoint);
        {
            Guard guard(lock);
            lanes[Developer].ready=false;
            lanes[Developer].hits.clear();
        }
        fprintf(stderr,"[developer] unavailable (code %d). User gets all work. Retry in 60s.\n",code);
        sleep(60);
    }
}

// Keep both key schedules hot so switching lanes does not regenerate a key.
struct alignas(64) Core {
    alignas(16) __m128i key[616];
    Job job;
    byte_t initialized;
    uint32_t a[32],b[32],counter;
};
static Core cores[4][2]{};
static void batch(int worker) {
    int index;
    {
        Guard guard(lock);
        index=scheduler.take(rate,lanes[Developer].ready)?Developer:User;
        auto &c=cores[worker][index];
        auto &incoming=lanes[index].job;
        if(c.job.generation!=incoming.generation) {
            c.job=incoming;
            c.job.nonce[8]=worker;
            c.initialized=0;
        }
    }
    auto &lane=lanes[index];
    auto &c=cores[worker][index];
    alignas(16) byte_t digest[32];
    for(unsigned i=0;i<batch_size;i++,c.counter++) {
        memcpy(c.job.nonce+11,&c.counter,4);
        Verus2hash(digest,c.job.half,c.job.nonce,c.key,&c.initialized,c.a,c.b,c.key+552,c.key+584,9);
        if(digest[31]>c.job.target[0]) continue;
        std::reverse(digest,digest+32);
        if(memcmp(digest,c.job.target,32)<=0) {
            Guard guard(lock);
            if(lane.ready && lane.job.generation==c.job.generation && lane.hits.size()<256)
                lane.hits.push_back({hexstr(digest,8),hexstr(c.job.nonce,15)});
        }
    }
    Guard guard(lock);
    lane.hashes+=batch_size;
}

static bool configure(const string &setting) {
    int parsed=donation::parse(setting);
    if(parsed<0) {
        fputs("Enter 0 to 100 with up to two decimals, without a % sign.\n",stderr);
        return false;
    }
    rate=parsed;
    printf("User %.2f%% | Developer donation %.2f%% of hash work\n",
           (donation::scale-rate)/100.,rate/100.);
    if(rate) printf("Developer address %s on your selected pool\n",donation::address);
    else puts("Donation disabled. No developer connection.");
    if(rate==donation::scale) puts("100% donation. No work will go to your account.");
    return true;
}

static int run(int argc,char **argv) {
    static_assert(sizeof(void*)==4, "ARM32 only");
    setbuf(stdout,nullptr);
    printf("VerusHash ARM32 %s  |  %s\n",APP_VERSION,APP_TARGET);
    if(argc==2 && string(argv[1])=="--self-test") return self_test();
    if(argc==3 && string(argv[1])=="--donation-info") return configure(argv[2])?0:1;
    if(argc!=5 && argc!=6) {
        puts("Usage: miner HOST PORT ACCOUNT[.worker] THREADS(1-4) [DONATION_PERCENT] or --self-test");
        puts("Default developer donation 2%. Enter 0 to disable, 100 to donate all work.");
        return 1;
    }
    string host=argv[1],port=argv[2],account=argv[3],threads=argv[4];
    if(host.empty() || host.size()>253 || host.find_first_not_of(
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-")!=string::npos ||
        port.empty() || port.size()>5 || port.find_first_not_of("0123456789")!=string::npos ||
        atoi(argv[2])<1 || atoi(argv[2])>65535 || account.empty() || account.size()>128 ||
        account.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._@-")!=string::npos ||
        threads.size()!=1 || threads[0]<'1' || threads[0]>'4') return 1;
    if(!configure(argc==6?argv[5]:donation::default_rate)) return 1;
    const int workers=threads[0]-'0';
    required=rate==donation::scale?Developer:User;
    signal(SIGALRM,SIG_DFL);
    signal(SIGPIPE,SIG_IGN);
    alarm(210);
    std::thread(primary,host,port,required==User?account:string(donation::address)).detach();
    {
        std::unique_lock<std::mutex> guard(lock);
        ready.wait(guard,[]{return lanes[required].ready;});
    }
    if(required==User && rate) std::thread(optional_donation).detach();
    printf("VerusHash 2.3 threads=%d\n",workers);
    for(int k=1;k<workers;k++) std::thread([k]{for(;;) batch(k);}).detach();
    auto last=Clock::now();
    unsigned long long previous=0;
    for(;;) {
        batch(0);
        auto now=Clock::now();
        double elapsed=std::chrono::duration<double>(now-last).count();
        if(elapsed<15) continue;
        alarm(210);
        int temp=sensor("/sys/class/thermal/thermal_zone3/temp");
        int freq=sensor("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq");
        if(temp>=0 && freq>=0) printf("zone3 %.1f C %d MHz\n",temp/1000.0,freq/1000);
        unsigned long long total,dev,skipped,accepted[2],rejected[2];
        {
            Guard guard(lock);
            dev=lanes[Developer].hashes;
            total=lanes[User].hashes+dev;
            skipped=scheduler.missed*batch_size;
            for(int i=0;i<2;i++) {
                accepted[i]=lanes[i].accepted;
                rejected[i]=lanes[i].rejected;
            }
        }
        printf("%.1f kH/s\n",(total-previous)/1000./elapsed);
        printf("Hashes user=%llu developer=%llu (%.3f%%) skipped=%llu | accepted/rejected user=%llu/%llu developer=%llu/%llu\n",
            total-dev,dev,100.*dev/total,skipped,accepted[0],rejected[0],accepted[1],rejected[1]);
        previous=total;
        last=now;
    }
}

int main(int argc,char **argv) {
    int status=run(argc,argv);
    if(status) stop(status);
    _exit(0);
}
