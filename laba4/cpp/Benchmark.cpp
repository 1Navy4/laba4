#include "Benchmark.h"

#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

BenchStats measure(const function<double()>& run, int warmup, int iterations) {
    for (int i = 0; i < warmup; ++i) run();
    vector<double> v;
    v.reserve(iterations);
    for (int i = 0; i < iterations; ++i) v.push_back(run());

    BenchStats s;
    if (v.empty()) return s;
    double sum = 0;
    for (double x : v) sum += x;
    s.mean = sum / v.size();
    s.min = *min_element(v.begin(), v.end());
    s.max = *max_element(v.begin(), v.end());
    double sq = 0;
    for (double x : v) sq += (x - s.mean) * (x - s.mean);
    s.stddev = sqrt(sq / v.size());
    return s;
}
