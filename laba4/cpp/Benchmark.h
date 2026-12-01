#pragma once
#include <functional>

// Аналог BenchmarkDotNet: прогрев + N замеров, статистика
struct BenchStats {
    double mean = 0, min = 0, max = 0, stddev = 0;
};

BenchStats measure(const std::function<double()>& run, int warmup, int iterations);
