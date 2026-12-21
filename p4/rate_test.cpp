#include "src/capture_rate.hpp"
#include <cassert>
#include <cstdio>
int main(){
    fm::CaptureRate s;
    auto run=[&](unsigned samples, unsigned packets, double base){
        unsigned changes=0;
        for(unsigned i=0; i<packets; ++i)
            changes+=s.add(samples, base+i*.01);
        return changes;
    };
    assert(run(480,1000,0)==0 && s.rate==48000);
    s.gap();
    assert(run(441,550,10)==0 && s.rate==48000);
    assert(run(441,450,15.5)==1 && s.rate==44100);
    assert(run(441,1000,20.5)==0 && s.rate==44100);
    assert(run(480,1000,32)==1 && s.rate==48000);
    assert(run(403,1300,42)==0 && s.rate==48000);
    std::puts("PASS capture-rate 48/44.1/48 kHz transitions, pauses, unsupported rates and two-window stability");
}
