#include "Animal.h"

Animal::Animal(int x, int y, int d, int k, AnimalType t)
    : x(x), y(y), direction(d), k_param(k), type(t), 
      steps_taken(0), age(0), alive(true) {}

Animal::~Animal() {}

void Animal::eat(int count) {
}

void Animal::move(int width, int height) {
    int speed = get_speed();

    x = (x + DX[direction] * speed) % width;
    y = (y + DY[direction] * speed) % height;

    if (x < 0) x += width;
    if (y < 0) y += height;

    steps_taken++;

    if (steps_taken >= k_param) {
        direction = (direction + 1) % 4;
        steps_taken = 0;
    }
}
