#pragma once
#include <vector>

#include "Car.h"

struct ProcessingResult {
    std::vector<Car> cars;
    double ms = 0.0;
};

// Обработка без многопоточности
ProcessingResult filterSequential(const std::vector<Car>& data, const CarCriteria& k);

// Обработка в нескольких потоках: массив делится на блоки, результаты склеиваются по порядку
ProcessingResult filterParallel(const std::vector<Car>& data, const CarCriteria& k, int threads);
