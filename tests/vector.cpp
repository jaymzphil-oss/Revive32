#include "crypto/verus_hash.h"
#include <cstdio>
int main(){
    ForceCPUVerusOptimized(false);
    CVerusHashV2::init();
    CVerusHashV2 hash(9);
    unsigned char block[1487]={}, digest[32], aggregate[32]={};
    block[0]=4;
    block[140]=0xfd; block[141]=0x40; block[142]=5;
    block[143]=9; block[148]=1;
    for(int i=215;i<424;i++) block[i]=(i*17+3)&255;
    for(unsigned i=0;i<1024;i++){
        memcpy(block+1483,&i,4);
        hash.Reset();
        hash.Write(block,sizeof block);
        hash.Finalize2b(digest);
        for(int j=0;j<32;j++) aggregate[j]^=digest[j];
        if(!i) { for(auto v:digest) printf("%02x",v); puts(""); }
    }
    for(auto v:aggregate) printf("%02x",v);
    puts("");
}
