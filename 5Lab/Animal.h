#ifndef ANIMAL_H
#define ANIMAL_H

#include "Config.h"

enum AnimalType { PREY, PREDATOR };

class Animal {
public:
    int x, y;
    int direction;
    int k_param;
    int steps_taken;
    int age;
    bool alive;
    AnimalType type;

    Animal(int x, int y, int d, int k, AnimalType t);
    virtual ~Animal();

    void move(int width, int height);

    virtual int get_speed() const = 0;
    virtual int get_max_age() const = 0;
    virtual Animal* try_reproduce() = 0;
    virtual void eat(int count);
};

#endif
