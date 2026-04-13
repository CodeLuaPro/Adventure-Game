#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct GameData {
    int rows;
    int cols;
    int gameState;

    int playerX;
    int playerY;
} GameData;

typedef struct Symbols {
    char player;
    char wall;
    char snake;
    char wolf;
    char empty;
    char goal;
    char border;
} Symbols;

#endif