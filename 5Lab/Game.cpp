#include "Game.h"
#include "Prey.h"
#include "Predator.h"
#include "SimpleMap.h" 

using namespace std;

struct Coord {
    int x, y;
    bool operator==(const Coord& other) const {
        return x == other.x && y == other.y;
    }
};

Game::Game(int n, int m, int t) : width(n), height(m), max_turns(t) {}

Game::~Game() {
    for (int i = 0; i < animals.get_size(); ++i) {
        delete animals[i];
    }
}

void Game::load_initial_state() {
    int R, W;
    cout << "Введите начальное количество Жертв (R) и Хищников (W): ";
    if (!(cin >> R >> W)) return;

    cout << "Введите параметры " << R << " жертв (x y d k):\n";
    for (int i = 0; i < R; ++i) {
        int x, y, d, k;
        cin >> x >> y >> d >> k;
        animals.push_back(new Prey(x, y, d, k));
    }

    cout << "Введите параметры " << W << " хищников (x y d k):\n";
    for (int i = 0; i < W; ++i) {
        int x, y, d, k;
        cin >> x >> y >> d >> k;
        animals.push_back(new Predator(x, y, d, k));
    }
}

void Game::move_phase() {
    for (int i = 0; i < animals.get_size(); ++i) {
        if (animals[i]->alive) {
            animals[i]->move(width, height);
        }
    }
}

void Game::eat_phase() {
    SimpleMap<Coord, DynamicArray<int>> cells;

    for (int i = 0; i < animals.get_size(); ++i) {
        if (animals[i]->alive) {
            Coord c = {animals[i]->x, animals[i]->y};
            cells[c].push_back(i);
        }
    }

    for (auto& pair : cells) {
        DynamicArray<int>& indices = pair.value;
        
        bool has_predator = false;
        int predator_idx = -1;
        int prey_count = 0;

        for (int k = 0; k < indices.get_size(); ++k) {
            int idx = indices[k];
            if (animals[idx]->type == PREDATOR) {
                if (!has_predator) {
                    has_predator = true;
                    predator_idx = idx;
                }
            } else {
                prey_count++;
            }
        }

        if (has_predator && prey_count > 0) {
            animals[predator_idx]->eat(prey_count);
            for (int k = 0; k < indices.get_size(); ++k) {
                int idx = indices[k];
                if (animals[idx]->type == PREY) {
                    animals[idx]->alive = false;
                }
            }
        }
    }
}

void Game::age_phase() {
    for (int i = 0; i < animals.get_size(); ++i) {
        if (animals[i]->alive) animals[i]->age++;
    }
}

void Game::reproduction_phase() {
    DynamicArray<Animal*> babies;
    for (int i = 0; i < animals.get_size(); ++i) {
        if (animals[i]->alive) {
            Animal* baby = animals[i]->try_reproduce();
            if (baby) babies.push_back(baby);
        }
    }
    for (int i = 0; i < babies.get_size(); ++i) {
        animals.push_back(babies[i]);
    }
}

void Game::extinction_phase() {
    for (int i = animals.get_size() - 1; i >= 0; --i) {
        Animal* a = animals[i];
        bool old_age = (a->age >= a->get_max_age());
        
        if (!a->alive || old_age) {
            delete a;
            animals.remove_at(i);
        }
    }
}

void Game::run(bool visualize, int delay_ms) {
    for (int i = 0; i < max_turns; ++i) {
        move_phase();
        eat_phase();
        age_phase();
        reproduction_phase();
        extinction_phase();
    }
}

void Game::print_grid() const {
    struct Counts { int prey = 0; int predator = 0; };
    SimpleMap<Coord, Counts> map_counts;

    for (int i = 0; i < animals.get_size(); ++i) {
        Coord c = {animals[i]->x, animals[i]->y};
        if (animals[i]->type == PREY) {
            map_counts[c].prey++;
        } else {
            map_counts[c].predator++;
        }
    }

    cout << "\nРезультат моделирования:\n";
    
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Coord c = {x, y};
            Counts cnt = map_counts[c]; 

            if (cnt.prey > 0) {
                cout << "+" << cnt.prey;
            } else if (cnt.predator > 0) {
                cout << "-" << cnt.predator;
            } else {
                cout << "*";
            }
        }
        cout << "\n";
    }
}