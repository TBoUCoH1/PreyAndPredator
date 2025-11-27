#ifndef PREDATOR_H
#define PREDATOR_H

#include "Animal.h"

class Predator : public Animal {
private:
    int eaten_count;
public:
    Predator(int x, int y, int d, int k);
    int get_speed() const override;
    int get_max_age() const override;
    void eat(int count) override;
    Animal* try_reproduce() override;
};

#endif
