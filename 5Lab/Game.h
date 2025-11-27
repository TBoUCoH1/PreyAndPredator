#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "Animal.h"
#include "DynamicArray.h"

class Game {
private:
    int width, height, max_turns;

    DynamicArray<Animal*> animals; 

    void move_phase();
    void eat_phase();
    void age_phase();
    void reproduction_phase();
    void extinction_phase();

public:
    Game(int n, int m, int t);
    ~Game();

    void load_initial_state();
    void setup_random_world(int num_prey, int num_predators);
    void run(bool visualize = false, int delay_ms = 500);
    void print_grid() const;
};

#endif
