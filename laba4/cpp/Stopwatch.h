#pragma once
#include <chrono>

// Аналог StopWatch из .NET на базе steady_clock
class Stopwatch {
public:
    void start() { begin_ = Clock::now(); }
    double stopMs() const {
        return std::chrono::duration<double, std::milli>(Clock::now() - begin_).count();
    }
private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point begin_{Clock::now()};
};
