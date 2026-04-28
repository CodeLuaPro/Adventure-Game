#include "enemies.h"

// this function moves the snake in a random direction
int moveSnake(GameData *gameData, int **map, IntValues *intValues) {
    int valid = 0;
    // generate random direction for snake to move in
    int deltaX = randomUCP(-1, 1);
    int deltaY = randomUCP(-1, 1);

    int oldX = gameData->snakeX;
    int oldY = gameData->snakeY;

    int newX = oldX + deltaX;
    int newY = oldY + deltaY;

    // check that the new position is within bounds and not a wall, if valid update new snake position
    if (newY >= 0 && newY < gameData->rows && newX >= 0 && newX < gameData->cols && (map[newY][newX] == intValues->empty || map[newY][newX] == intValues->player)) {
        gameData->newSnakeX = newX;
        gameData->newSnakeY = newY;
        valid = 1;
    }
    return valid;
}

// check that the snake can bite the player
int checkLossSnake(GameData *gameData, int **map) {
    int loss = 0;
    //calculate the distance between the player and the snake
    int xDiff = gameData->playerX - gameData->snakeX;
    int yDiff = gameData->playerY - gameData->snakeY;

    //if the difference is less than 2 tiles, eat the player
    if (xDiff > -2 && xDiff < 2 && yDiff > -2 && yDiff < 2) {
        gameData->newSnakeX = gameData->playerX;
        gameData->newSnakeY = gameData->playerY;
        loss = 1;
    }
    return loss;
}

// move the wolf in a random direction
int moveWolf(GameData *gameData, int **map, IntValues *intValues) {
    int valid = 0;
    // choose the axis along which to move, and generate a move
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

    // check that the new position is within bounds and not a wall, if valid update new wolf position
    if (newWolfY >= 0 && newWolfY < gameData->rows && newWolfX >= 0 && newWolfX < gameData->cols && (map[newWolfY][newWolfX] == intValues->empty || map[newWolfY][newWolfX] == intValues->player)) {
        valid = 1;
    }
    return valid;
}

int checkLossWolf(GameData *gameData, int **map) {
    int loss = 0;
    //calculate the distance between the player and the wolf
    int xDiff = gameData->playerX - gameData->wolfX;
    int yDiff = gameData->playerY - gameData->wolfY;

    //if the difference is less than 2 tiles, eat the player
    if ((xDiff > -2 && xDiff < 2 && yDiff == 0) || (yDiff > -2 && yDiff < 2 && xDiff == 0)) {
        gameData->newWolfX = gameData->playerX;
        gameData->newWolfY = gameData->playerY;
        loss = 1;
    }
    return loss;
}