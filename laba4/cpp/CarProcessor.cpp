#include "CarProcessor.h"

#include <algorithm>
#include <functional>
#include <thread>

#include "Stopwatch.h"

using namespace std;

namespace {
// Запускает threads потоков, каждый вызывает job(номер потока), и ждёт их завершения
void runThreads(int threads, const function<void(int)>& job) {
    vector<thread> pool;
    pool.reserve(threads);
    for (int t = 0; t < threads; ++t) pool.emplace_back(job, t);
    for (auto& th : pool) th.join();
}
}  // namespace

ProcessingResult filterSequential(const vector<Car>& data, const CarCriteria& k) {
    ProcessingResult r;
    Stopwatch sw;
    sw.start();
    for (const Car& c : data) {
        if (matches(c, k)) r.cars.push_back(c);
    }
    r.ms = sw.stopMs();
    return r;
}

ProcessingResult filterParallel(const vector<Car>& data, const CarCriteria& k, int threads) {
    threads = max(1, threads);
    ProcessingResult r;
    const size_t n = data.size();
    const size_t chunk = (n + threads - 1) / threads;
    vector<vector<size_t>> found(threads);  // у каждого потока свой список индексов — без блокировок

    Stopwatch sw;
    sw.start();

    // Этап 1: каждый поток просматривает свой блок и запоминает только индексы подходящих машин
    runThreads(threads, [&](int t) {
        size_t from = min(n, static_cast<size_t>(t) * chunk);
        size_t to = min(n, from + chunk);
        for (size_t i = from; i < to; ++i) {
            if (matches(data[i], k)) found[t].push_back(i);
        }
    });

    // Позиция, с которой каждый поток будет писать в общий результат (порядок сохраняется)
    vector<size_t> offset(threads);
    size_t total = 0;
    for (int t = 0; t < threads; ++t) {
        offset[t] = total;
        total += found[t].size();
    }
    r.cars.resize(total);

    // Этап 2: потоки параллельно копируют найденные машины в свои непересекающиеся участки результата
    runThreads(threads, [&](int t) {
        for (size_t j = 0; j < found[t].size(); ++j) r.cars[offset[t] + j] = data[found[t][j]];
    });

    r.ms = sw.stopMs();
    return r;
}
