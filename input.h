#ifndef INPUT_H
#define INPUT_H
#include "structs.h"
#include "utils.h"

char readInput();
int checkInput(char input, GameData *gameData, int **map);

#endif