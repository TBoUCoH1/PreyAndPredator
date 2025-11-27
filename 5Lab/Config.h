#ifndef CONFIG_H
#define CONFIG_H

const int MAX_AGE_PREY = 15;      // Жертва умирает в 15
const int MAX_AGE_PREDATOR = 25;  // Хищник умирает в 25
const int AGE_REP_PREY_1 = 5;     // Размножение жертвы в 5
const int AGE_REP_PREY_2 = 10;    // Размножение жертвы в 10
const int PREDATOR_REP_FOOD = 2;  // Хищнику нужно 2 жертвы для размножения

const int DX[] = {0, 1, 0, -1};
const int DY[] = {-1, 0, 1, 0};

#endif
