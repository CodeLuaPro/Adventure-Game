#ifndef MAP_H
#define MAP_H
#include "structs.h"
#include "utils.h"

int **createMap(char* filename, GameData *gameData);
void freeMap(int **map, GameData *gameData);
void printMap(int **map, GameData *gameData, Symbols *symbols);
void updateCells(int **map, int oldX, int oldY, int newX, int newY, int replacement);

#endif