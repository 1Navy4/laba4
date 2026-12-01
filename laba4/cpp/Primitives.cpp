#include "Primitives.h"

#include <chrono>
#include <thread>
#if defined(_MSC_VER)
#include <immintrin.h>
#endif

using namespace std;

namespace {
inline void cpuRelax() {
#if defined(_MSC_VER)
    _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_pause();
#elif defined(__aarch64__)
    asm volatile("yield");
#endif
}
}  // namespace

void MutexLock::lock() { m_.lock(); }
void MutexLock::unlock() { m_.unlock(); }

void SemaphoreLock::lock() { s_.acquire(); }
void SemaphoreLock::unlock() { s_.release(); }

void SpinLock::lock() {
    while (flag_.test_and_set(memory_order_acquire)) {
        cpuRelax();
    }
}
void SpinLock::unlock() { flag_.clear(memory_order_release); }

void SpinWaitLock::lock() {
    constexpr int kSpin = 64;
    constexpr int kYield = 256;
    int spins = 0;
    while (flag_.test_and_set(memory_order_acquire)) {
        ++spins;
        if (spins < kSpin) {
            cpuRelax();
        } else if (spins < kYield) {
            this_thread::yield();
        } else {
            this_thread::sleep_for(chrono::microseconds(1));
        }
    }
}
void SpinWaitLock::unlock() { flag_.clear(memory_order_release); }

void MonitorLock::lock() {
    unique_lock<mutex> g(m_);
    cv_.wait(g, [this] { return !busy_; });
    busy_ = true;
}
void MonitorLock::unlock() {
    {
        lock_guard<mutex> g(m_);
        busy_ = false;
    }
    cv_.notify_one();
}

vector<unique_ptr<ILock>> makeAllLocks() {
    vector<unique_ptr<ILock>> v;
    v.push_back(make_unique<MutexLock>());
    v.push_back(make_unique<SemaphoreLock>());
    v.push_back(make_unique<SpinLock>());
    v.push_back(make_unique<SpinWaitLock>());
    v.push_back(make_unique<MonitorLock>());
    return v;
}
