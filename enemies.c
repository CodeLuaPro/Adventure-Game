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