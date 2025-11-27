#include <iostream>
#include "Game.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "");

    int N, M, T;
    cout << "Введите размеры поля (N M) и количество ходов (T): ";
    
    if (cin >> N >> M >> T) {
        Game game(N, M, T);
        game.load_initial_state();
        
        cout << "Запуск симуляции...\n";
        game.run();
        
        game.print_grid();
    }
    return 0;
}
