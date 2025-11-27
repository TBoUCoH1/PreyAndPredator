#include "Predator.h"

Predator::Predator(int x, int y, int d, int k) 
    : Animal(x, y, d, k, PREDATOR), eaten_count(0) {}

int Predator::get_speed() const { return 2; }

int Predator::get_max_age() const { return MAX_AGE_PREDATOR; }

void Predator::eat(int count) {
    eaten_count += count;
}

Animal* Predator::try_reproduce() {
    if (eaten_count >= PREDATOR_REP_FOOD) {
        eaten_count -= PREDATOR_REP_FOOD;
        return new Predator(x, y, direction, k_param);
    }
    return nullptr;
}
