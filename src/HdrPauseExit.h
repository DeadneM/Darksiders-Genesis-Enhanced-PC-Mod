#pragma once
#include <atomic>
#include <cstdint>

namespace dg::hdr::game_ui {
inline std::atomic_bool transportActive{false};

// Camera and Slate run on different threads. Publish only the two pause
// edges, using the same monotonic clock as the existing camera observation.
class PauseExit {
    static constexpr uint64_t Paused=~uint64_t{0};
    std::atomic<uint64_t> state_{0};
public:
    static constexpr uint64_t DurationMs=350;

    void Observe(bool paused,uint64_t now){
        const auto previous=state_.load(std::memory_order_relaxed);
        if(paused!=(previous==Paused))
            state_.store(paused?Paused:now+DurationMs,std::memory_order_release);
    }
    bool Active(uint64_t now) const{
        const auto end=state_.load(std::memory_order_acquire);
        return end!=Paused&&now<end&&end-now<=DurationMs;
    }
    void Reset(){state_.store(0,std::memory_order_release);}
};
inline PauseExit pauseExit;
}
