#ifndef PREY_H
#define PREY_H

#include "Animal.h"

class Prey : public Animal {
public:
    Prey(int x, int y, int d, int k);
    int get_speed() const override;
    int get_max_age() const override;
    Animal* try_reproduce() override;
};

#endif
