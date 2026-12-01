#pragma once
#include <vector>

// Способы избежать взаимной блокировки (deadlock)
enum class PhilosopherStrategy {
    ResourceHierarchy,  // вилки берутся в порядке возрастания номера
    Waiter              // официант пускает за стол не более N-1 философа
};

struct PhilosopherStats {
    std::vector<int> meals;  // сколько раз поел каждый
    int violations = 0;      // сколько раз два соседа ели одновременно (должно быть 0)
    double ms = 0.0;
};

PhilosopherStats runPhilosophers(int count, int mealsEach, PhilosopherStrategy strategy, bool verbose);
