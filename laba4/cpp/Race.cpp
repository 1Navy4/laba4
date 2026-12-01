#include "Race.h"

#include <algorithm>
#include <atomic>
#include <barrier>
#include <thread>

#include "Stopwatch.h"

using namespace std;

char randomAscii(mt19937& rng) {
    return static_cast<char>(33 + rng() % 94);
}

static string head(const string& s) {
    return s.substr(0, min<size_t>(60, s.size()));
}

RaceResult runRace(ILock& lock, int threads, int charsPerThread) {
    RaceResult res;
    res.primitive = lock.name();
    res.expectedSize = static_cast<size_t>(threads) * charsPerThread;

    string log;
    log.reserve(res.expectedSize);
    vector<int> order;
    order.reserve(threads);

    atomic<int> ready{0};
    atomic<bool> go{false};
    vector<thread> pool;
    pool.reserve(threads);

    for (int id = 0; id < threads; ++id) {
        pool.emplace_back([&, id] {
            mt19937 rng(12345u + id);
            ready.fetch_add(1);
            while (!go.load(memory_order_acquire)) this_thread::yield();
            for (int i = 0; i < charsPerThread; ++i) {
                char c = randomAscii(rng);
                lock_guard<ILock> g(lock);
                log.push_back(c);
            }
            lock_guard<ILock> g(lock);
            order.push_back(id + 1);
        });
    }
    while (ready.load() < threads) this_thread::yield();

    Stopwatch sw;
    sw.start();
    go.store(true, memory_order_release);
    for (auto& t : pool) t.join();
    res.ms = sw.stopMs();

    res.finishOrder = order;
    res.logSize = log.size();
    res.sample = head(log);
    return res;
}

RaceResult runBarrierRace(int threads, int rounds) {
    RaceResult res;
    res.primitive = "Barrier";
    res.expectedSize = static_cast<size_t>(threads) * rounds;

    string log;
    log.reserve(res.expectedSize);
    vector<char> slots(threads);
    vector<int> order(threads, 0);
    atomic<int> place{0};

    // Completion-функция выполняется ровно одним потоком, когда все дошли до барьера
    barrier sync(threads, [&]() noexcept { log.append(slots.begin(), slots.end()); });

    atomic<int> ready{0};
    atomic<bool> go{false};
    vector<thread> pool;
    for (int id = 0; id < threads; ++id) {
        pool.emplace_back([&, id] {
            mt19937 rng(12345u + id);
            ready.fetch_add(1);
            while (!go.load(memory_order_acquire)) this_thread::yield();
            for (int r = 0; r < rounds; ++r) {
                slots[id] = randomAscii(rng);
                sync.arrive_and_wait();
            }
            order[place.fetch_add(1)] = id + 1;
        });
    }
    while (ready.load() < threads) this_thread::yield();

    Stopwatch sw;
    sw.start();
    go.store(true, memory_order_release);
    for (auto& t : pool) t.join();
    res.ms = sw.stopMs();

    res.finishOrder = order;
    res.logSize = log.size();
    res.sample = head(log);
    return res;
}
