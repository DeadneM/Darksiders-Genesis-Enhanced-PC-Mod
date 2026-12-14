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
    // The recorded layer outlives the visible menu by several hundred ms.
    // Fade once, then keep the residual backdrop suppressed until Slate clears it.
    static constexpr uint64_t FadeMs=160;
    static constexpr uint64_t DurationMs=800;

    void Observe(bool paused,uint64_t now){
        const auto previous=state_.load(std::memory_order_relaxed);
        if(paused!=(previous==Paused))
            state_.store(paused?Paused:now+DurationMs,std::memory_order_release);
    }
    float Release(uint64_t now) const{
        const auto end=state_.load(std::memory_order_acquire);
        if(end==Paused||now>=end||end-now>DurationMs)return 0.f;
        const auto elapsed=DurationMs-(end-now);
        if(elapsed>=FadeMs)return 1.f;
        const float t=float(elapsed)/float(FadeMs);
        return t*t*(3.f-2.f*t);
    }
    void Reset(){state_.store(0,std::memory_order_release);}
};
inline PauseExit pauseExit;
}
