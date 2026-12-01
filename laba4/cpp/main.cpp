#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

#include "Benchmark.h"
#include "CarGenerator.h"
#include "CarProcessor.h"
#include "Philosophers.h"
#include "Primitives.h"
#include "Race.h"

using namespace std;

namespace {

int readInt(const string& prompt, int def) {
    cout << prompt << " [" << def << "]: ";
    string line;
    if (!getline(cin, line) || line.empty()) return def;
    try { return stoi(line); } catch (...) { return def; }
}

void printRace(const RaceResult& r) {
    cout << left << setw(11) << r.primitive << right << fixed << setprecision(3) << setw(10)
         << r.ms << " мс | в логе " << r.logSize << "/" << r.expectedSize << " символов\n";
    cout << "  Порядок финиша (потоки): ";
    for (int id : r.finishOrder) cout << id << ' ';
    cout << "\n  Начало лога: " << r.sample << "\n";
}

void taskRace() {
    int threads = readInt("Число потоков", 8);
    int chars = readInt("Символов на поток", 1000);
    cout << "\n=== Гонка потоков (случайные символы ASCII) ===\n";
    for (auto& lock : makeAllLocks()) printRace(runRace(*lock, threads, chars));
    printRace(runBarrierRace(threads, chars));
}

void taskBenchmark() {
    int threads = readInt("Число потоков", 8);
    int chars = readInt("Символов на поток", 2000);
    int iters = readInt("Число замеров", 10);
    cout << "\n=== Сравнение скорости примитивов (прогрев 2 + " << iters << " замеров) ===\n";
    cout << left << setw(11) << "Примитив" << right << setw(12) << "mean, мс" << setw(12) << "min, мс"
         << setw(12) << "max, мс" << setw(12) << "stddev" << "\n";
    auto row = [&](const string& name, const BenchStats& s) {
        cout << left << setw(11) << name << right << fixed << setprecision(3) << setw(12) << s.mean
             << setw(12) << s.min << setw(12) << s.max << setw(12) << s.stddev << "\n";
    };
    for (auto& lock : makeAllLocks()) {
        row(lock->name(), measure([&] { return runRace(*lock, threads, chars).ms; }, 2, iters));
    }
    row("Barrier", measure([&] { return runBarrierRace(threads, chars).ms; }, 2, iters));
}

void printCars(const vector<Car>& cars, size_t limit) {
    for (size_t i = 0; i < cars.size() && i < limit; ++i) {
        const Car& c = cars[i];
        cout << "  " << setw(9) << left << c.brand << setw(13) << c.bodyType << right << setw(8)
             << c.year << " г." << setw(9) << c.mileage << " км" << setw(10) << fixed
             << setprecision(0) << c.price << " руб.\n";
    }
    if (cars.size() > limit) cout << "  ... и ещё " << cars.size() - limit << "\n";
}

void taskCars() {
    int size = readInt("Размер массива", 5000000);
    int threads = clamp(readInt("Количество потоков", static_cast<int>(max(2u, thread::hardware_concurrency()))), 1, 256);
    CarCriteria k;
    k.priceMin = readInt("Цена от (Ц1)", 1000000);
    k.priceMax = readInt("Цена до (Ц2)", 3000000);
    k.maxMileage = readInt("Максимальный пробег (П)", 100000);
    k.minYear = readInt("Минимальный год выпуска (Г)", 2015);

    auto cars = generateCars(static_cast<size_t>(size), 42);
    auto seq = filterSequential(cars, k);
    auto par = filterParallel(cars, k, threads);

    cout << "\n=== Подбор автомобилей (вариант 17) ===\n";
    cout << fixed << setprecision(3);
    cout << "Без многопоточности: " << seq.ms << " мс, найдено " << seq.cars.size() << "\n";
    cout << "С многопоточностью (" << threads << " потоков): " << par.ms << " мс, найдено "
         << par.cars.size() << "\n";
    if (par.ms > 0) cout << "Ускорение: " << seq.ms / par.ms << "x\n";
    cout << "Совпадение результатов: " << (seq.cars.size() == par.cars.size() ? "да" : "НЕТ") << "\n";
    cout << "Первые найденные:\n";
    printCars(par.cars, 10);
}

void taskPhilosophers() {
    int n = readInt("Число философов", 5);
    int meals = readInt("Приёмов пищи на философа", 3);
    int verbose = readInt("Подробный вывод (1 - да, 0 - нет)", 1);
    for (auto s : {PhilosopherStrategy::ResourceHierarchy, PhilosopherStrategy::Waiter}) {
        cout << "\n=== Обедающие философы: "
             << (s == PhilosopherStrategy::ResourceHierarchy ? "иерархия ресурсов" : "официант (N-1 за столом)")
             << " ===\n";
        auto st = runPhilosophers(n, meals, s, verbose != 0);
        cout << "Время: " << fixed << setprecision(1) << st.ms << " мс. Съедено: ";
        for (int m : st.meals) cout << m << ' ';
        cout << "\nОдновременно ели соседи (нарушений): " << st.violations << "\n";
    }
}

}  // namespace

int main() {
    while (true) {
        cout << "\n===== Лабораторная работа №4. Многопоточность (C++) =====\n"
                "1. Гонка потоков + примитивы синхронизации\n"
                "2. Бенчмарк примитивов\n"
                "3. Многопоточная обработка (вариант 17: автомобили)\n"
                "4. Обедающие философы\n"
                "0. Выход\n";
        switch (readInt("Выбор", 0)) {
            case 1: taskRace(); break;
            case 2: taskBenchmark(); break;
            case 3: taskCars(); break;
            case 4: taskPhilosophers(); break;
            default: return 0;
        }
    }
}
