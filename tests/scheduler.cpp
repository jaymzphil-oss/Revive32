#include "../src/donation.h"
#include <cassert>
#include <cstdio>
int main() {
    using namespace donation;
    assert(parse(default_rate)==200);
    assert(parse("1.5")==150 && parse("0.01")==1 && parse("100.0")==10000);
    for (auto bad : {"", "-1", "2%", "100.01", "101", "00", "1e1", "0.011", ".5", "5.", "NaN", "2 3"})
        assert(parse(bad)==-1);
    for(unsigned bp=0;bp<=scale;bp++) {
        char input[16];
        snprintf(input,sizeof input,"%u.%02u",bp/100,bp%100);
        assert(parse(input)==int(bp));
        Scheduler s;
        unsigned count=0;
        for(unsigned i=1;i<=scale;i++) {
            count+=s.take(bp,true);
            assert(count==i*bp/scale);
        }
    }
    Scheduler s;
    for(int i=1;i<=100;i++) assert(s.take(200,i!=50)==(i==100));
    assert(s.missed==1);
    puts("PASS  all 10,001 rates, prefix counts, malformed input and missed slots");
}
