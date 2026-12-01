#pragma once
#include <string>

// Вариант 17: автомобиль в продаже
struct Car {
    std::string brand;     // марка
    double price;          // цена, руб.
    int mileage;           // пробег, км
    std::string bodyType;  // тип кузова
    int year;              // год выпуска
};

// Критерии: цена от Ц1 до Ц2, максимальный пробег П, минимальный год выпуска Г
struct CarCriteria {
    double priceMin;
    double priceMax;
    int maxMileage;
    int minYear;
};

inline bool matches(const Car& c, const CarCriteria& k) {
    return c.price >= k.priceMin && c.price <= k.priceMax &&
           c.mileage <= k.maxMileage && c.year >= k.minYear;
}
