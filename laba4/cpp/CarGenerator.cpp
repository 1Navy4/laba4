#include "CarGenerator.h"

#include <random>

using namespace std;

vector<Car> generateCars(size_t count, unsigned seed) {
    static const char* brands[] = {"Toyota", "BMW", "Lada", "Kia", "Hyundai",
                                   "Audi", "Mercedes", "Skoda", "Mazda", "Ford"};
    static const char* bodies[] = {"седан", "хэтчбек", "универсал", "внедорожник", "купе"};

    mt19937 rng(seed);
    uniform_int_distribution<int> brandD(0, 9), bodyD(0, 4);
    uniform_int_distribution<int> priceD(300000, 6000000);
    uniform_int_distribution<int> mileD(0, 300000);
    uniform_int_distribution<int> yearD(2000, 2026);

    vector<Car> cars;
    cars.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        cars.push_back(Car{brands[brandD(rng)], static_cast<double>(priceD(rng)),
                           mileD(rng), bodies[bodyD(rng)], yearD(rng)});
    }
    return cars;
}
