#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct GameData {
    int rows;
    int cols;
    int gameState;

    int playerX;
    int playerY;
    int newPlayerX;
    int newPlayerY;

    int goalX;
    int goalY;

    int snakeX;
    int snakeY;
    int newSnakeX;
    int newSnakeY;

    int wolfX;
    int wolfY;
    int newWolfX;
    int newWolfY;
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

typedef struct IntValues {
    int empty;
    int wall;
    int player;
    int goal;
    int snake;
    int wolf;
} IntValues;

#endif