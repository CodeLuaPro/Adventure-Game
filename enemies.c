#include "enemies.h"

int moveSnake(GameData *gameData, int **map, IntValues *intValues) {
    int valid = 0;
    int deltaX = randomUCP(-1, 1);
    int deltaY = randomUCP(-1, 1);

    int oldX = gameData->snakeX;
    int oldY = gameData->snakeY;

    int newX = oldX + deltaX;
    int newY = oldY + deltaY;

    if (newY >= 0 && newY < gameData->rows && newX >= 0 && newX < gameData->cols && (map[newY][newX] == intValues->empty || map[newY][newX] == intValues->player)) {
        gameData->newSnakeX = newX;
        gameData->newSnakeY = newY;
        valid = 1;
    }
    return valid;
}

int checkLossSnake(GameData *gameData, int **map) {
    int loss = 0;
    /*calculate the distance between the player and the snake*/
    int xDiff = gameData->playerX - gameData->snakeX;
    int yDiff = gameData->playerY - gameData->snakeY;

    /*if the difference is less than 2 tiles, eat the player*/
    if (xDiff > -2 && xDiff < 2 && yDiff > -2 && yDiff < 2) {
        gameData->newSnakeX = gameData->playerX;
        gameData->newSnakeY = gameData->playerY;
        loss = 1;
    }
    return loss;
}

int moveWolf(GameData *gameData, int **map, IntValues *intValues) {
    int valid = 0;
    int moveAxis = randomUCP(0, 1); // 0 for x-axis, 1 for y-axis
    int delta = randomUCP(-1, 1);
    if (moveAxis == 0) {
        gameData->newWolfX = gameData->wolfX + delta;
        gameData->newWolfY = gameData->wolfY;

    }
    else if (moveAxis == 1) {
        gameData->newWolfX = gameData->wolfX;
        gameData->newWolfY = gameData->wolfY + delta;

    }
    int newWolfX = gameData->newWolfX;
    int newWolfY = gameData->newWolfY;

    if (newWolfY >= 0 && newWolfY < gameData->rows && newWolfX >= 0 && newWolfX < gameData->cols && (map[newWolfY][newWolfX] == intValues->empty || map[newWolfY][newWolfX] == intValues->player)) {
        valid = 1;
    }
    return valid;
}

int checkLossWolf(GameData *gameData, int **map) {
    int loss = 0;
    /*calculate the distance between the player and the wolf*/
    int xDiff = gameData->playerX - gameData->wolfX;
    int yDiff = gameData->playerY - gameData->wolfY;

    /*if the difference is less than 2 tiles, eat the player*/
    if ((xDiff > -2 && xDiff < 2 && yDiff == 0) || (yDiff > -2 && yDiff < 2 && xDiff == 0)) {
        gameData->newWolfX = gameData->playerX;
        gameData->newWolfY = gameData->playerY;
        loss = 1;
    }
    return loss;
}