#pragma once
#include <random>
#include <string>
#include <vector>

#include "Primitives.h"

struct RaceResult {
    std::string primitive;
    double ms = 0.0;
    std::vector<int> finishOrder;  // номера потоков (с 1) в порядке финиша
    std::string sample;            // начало общего лога символов
    size_t logSize = 0;
    size_t expectedSize = 0;
};

// Случайный печатный символ ASCII (коды 33..126)
char randomAscii(std::mt19937& rng);

// Гонка: каждый поток charsPerThread раз пишет случайный символ в общий лог под защитой lock
RaceResult runRace(ILock& lock, int threads, int charsPerThread);

// Гонка на std::barrier: потоки идут "ноздря в ноздрю", символы раунда собираются в общий лог
RaceResult runBarrierRace(int threads, int rounds);
