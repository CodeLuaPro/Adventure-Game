#include <unistd.h>
#include "input.h"

char readInput() {
    char c;
    disableBuffer();
    read(0, &c, 1);
    enableBuffer();
    return c;
}

// determine the player's move based on the input
int checkInput(char input, GameData *gameData, int **map) {
    int newX = gameData->playerX;
    int newY = gameData->playerY;
    int result = 0;
    switch (input) {
        case 'w':
        // move up
            newY--;
            break;
        case 's':
            // move down
            newY++;
            break;
        case 'a':
            // move left
            newX--;
            break;
        case 'd':
            // move right
            newX++;
            break;
        default:
            break;
    }

    // check that the new position is within bounds and not a wall, if valid update new player position
    if (newX >= 0 && newY >= 0 && newX < gameData->cols && newY < gameData->rows && (map[newY][newX] == 0 || map[newY][newX] == 3)) { // it is valid
        gameData->newPlayerX = newX;
        gameData->newPlayerY = newY;
        result = 1;
    }
    return result;
}