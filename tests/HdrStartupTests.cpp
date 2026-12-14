#include "HdrStartup.h"
#include <chrono>
#include <iostream>
#include <thread>

using namespace std::chrono_literals;
using dg::hdr::startup::Result;
using dg::hdr::startup::ViewportSetup;

int main(){
    ViewportSetup early;
    for(int mode:{-1,0,3,4}){
        if(early.Await(mode,0ms)!=Result::Skipped){
            std::cerr<<"Unexpected startup wait for mode "<<mode<<'\n';
            return 1;
        }
    }
    early.Finish(true);
    early.Finish(false); // The legacy validation milestone follows the viewport report.
    if(early.Await(1,0ms)!=Result::Ready)return 2;

    ViewportSetup failed;
    failed.Finish(false);
    if(failed.Await(2,0ms)!=Result::Unavailable)return 3;

    ViewportSetup expired;
    if(expired.Await(1,0ms)!=Result::TimedOut)return 4;
    expired.Finish(true);
    if(expired.Await(1,0ms)!=Result::TimedOut)return 5;

    ViewportSetup pending;
    std::jthread worker([&pending]{
        std::this_thread::sleep_for(10ms);
        pending.Finish(true);
    });
    if(pending.Await(2,2s)!=Result::Ready)return 6;
    return 0;
}
