#include "Prey.h"

Prey::Prey(int x, int y, int d, int k) : Animal(x, y, d, k, PREY) {}

int Prey::get_speed() const { return 1; }

int Prey::get_max_age() const { return MAX_AGE_PREY; }

Animal* Prey::try_reproduce() {
    if (age == AGE_REP_PREY_1 || age == AGE_REP_PREY_2) {
        return new Prey(x, y, direction, k_param);
    }
    return nullptr;
}
