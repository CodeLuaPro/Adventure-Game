#ifndef UTILS_H
#define UTILS_H
#include "structs.h"

int charToInt(char c);
void copyFile(const char *src, const char *dest);
void readGameData(const char *filename, GameData *gameData);
void setForeground(char color);
void setBackground(char color);
void clearScreen();
void moveCursorToTop();
void printInstructions();
void disableBuffer();
void enableBuffer();
void initRandom();
int randomUCP(int low, int high);
int checkLossSnake(GameData *gameData, int **map);

#endif