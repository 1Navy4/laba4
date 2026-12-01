#include "Philosophers.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <random>
#include <semaphore>
#include <string>
#include <thread>

#include "Stopwatch.h"

using namespace std;

PhilosopherStats runPhilosophers(int n, int mealsEach, PhilosopherStrategy strategy, bool verbose) {
    n = max(2, n);
    vector<mutex> forks(n);
    counting_semaphore<> waiter(n - 1);
    mutex out;
    vector<atomic<int>> eating(n);  // 1, если философ сейчас ест (для проверки корректности)
    atomic<int> violations{0};
    PhilosopherStats stats;
    stats.meals.assign(n, 0);

    auto say = [&](int id, const string& msg) {
        if (!verbose) return;
        lock_guard<mutex> g(out);
        cout << "Философ " << id + 1 << ": " << msg << "\n";
    };

    // Вызывается, когда обе вилки уже у философа. Сообщение "доел" печатается ДО освобождения вилок,
    // поэтому в логе интервалы "ест ... доел" у соседей никогда не пересекаются.
    auto eat = [&](int id, int f1, int f2, mt19937& rng, uniform_int_distribution<int>& pause) {
        int leftNeighbor = (id + n - 1) % n, rightNeighbor = (id + 1) % n;
        eating[id] = 1;
        if (eating[leftNeighbor] == 1 || eating[rightNeighbor] == 1) ++violations;
        say(id, "берёт вилки " + to_string(f1 + 1) + " и " + to_string(f2 + 1) + ", ест");
        this_thread::sleep_for(chrono::milliseconds(pause(rng)));
        ++stats.meals[id];
        say(id, "доел, кладёт вилки " + to_string(f1 + 1) + " и " + to_string(f2 + 1));
        eating[id] = 0;
    };

    auto philosopher = [&](int id) {
        mt19937 rng(777u + id);
        uniform_int_distribution<int> pause(1, 3);
        const int left = id, right = (id + 1) % n;
        for (int m = 0; m < mealsEach; ++m) {
            say(id, "размышляет");
            this_thread::sleep_for(chrono::milliseconds(pause(rng)));

            if (strategy == PhilosopherStrategy::Waiter) {
                waiter.acquire();
                {
                    lock_guard<mutex> a(forks[left]);
                    lock_guard<mutex> b(forks[right]);
                    eat(id, left, right, rng, pause);
                }  // вилки освобождены (RAII), затем освобождаем место за столом
                waiter.release();
            } else {
                int first = min(left, right), second = max(left, right);
                lock_guard<mutex> a(forks[first]);
                lock_guard<mutex> b(forks[second]);
                eat(id, first, second, rng, pause);
            }
        }
        say(id, "закончил обед");
    };

    Stopwatch sw;
    sw.start();
    vector<thread> pool;
    for (int i = 0; i < n; ++i) pool.emplace_back(philosopher, i);
    for (auto& t : pool) t.join();
    stats.ms = sw.stopMs();
    stats.violations = violations.load();
    return stats;
}
