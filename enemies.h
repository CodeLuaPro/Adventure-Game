#ifndef ENEMIES_H
#define ENEMIES_H
#include "structs.h"
#include "utils.h"

int moveSnake(GameData *gameData, int **map, IntValues *intValues);
int checkLossSnake(GameData *gameData, int **map);
int checkLossWolf(GameData *gameData, int **map);
int moveWolf(GameData *gameData, int **map, IntValues *intValues);

#endif