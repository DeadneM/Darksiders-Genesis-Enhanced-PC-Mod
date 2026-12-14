#pragma once
#include "HdrSettings.h"
#include <chrono>
#include <condition_variable>
#include <mutex>

namespace dg::hdr::startup {
enum class Result { Skipped, Pending, Ready, Unavailable, TimedOut };

// Only the factory call that loaded our ASI can wait. The worker reports
// viewport setup, never the first frame (which needs the factory itself).
class ViewportSetup {
    std::mutex lock_;
    std::condition_variable changed_;
    Result state_=Result::Pending;
public:
    void Finish(bool installed){
        {
            std::lock_guard guard(lock_);
            if(state_!=Result::Pending)return;
            state_=installed?Result::Ready:Result::Unavailable;
        }
        changed_.notify_all();
    }

    Result Await(int mode,std::chrono::milliseconds limit=std::chrono::milliseconds(3000)){
        if(!PQ(mode))return Result::Skipped;
        std::unique_lock guard(lock_);
        if(!changed_.wait_for(guard,limit,[this]{return state_!=Result::Pending;}))
            state_=Result::TimedOut;
        return state_;
    }
};
}
