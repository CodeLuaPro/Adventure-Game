#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include "main.h"

#include <stdio.h> //REMOVE THIS LATER


int main(int argc, char *argv[]) {
    int mapFd;
    int stateFd;

    if (argc != 2) {
        write(2, "Usage: ./escape <map_file>\n", 28);
        
        return 1;
    }

    if ((stateFd = open("state.txt", O_RDONLY)) == -1) {
        write(2, "Error: Could not open state file\n", 34);
        close(stateFd);
        return 1;
    }

    if ((mapFd = open("map.txt", O_RDONLY)) == -1) {
        write(2, "Error: Could not open map file\n", 32);
        close(mapFd);
        return 1;
    }

    close(stateFd);
    close(mapFd);

    GameData *gameData = (GameData*)malloc(sizeof(GameData));
    Symbols *symbols = (Symbols*)malloc(sizeof(Symbols));
    symbols->player = 'P';
    symbols->wall = ' ';
    symbols->snake = '~';
    symbols->wolf = 'W';
    symbols->empty = ' ';
    symbols->goal = 'G';
    symbols->border = '*';

    copyFile(argv[1], "state.txt");

    readGameData("map.txt", gameData);

    int **map = createMap("state.txt", gameData);

    clearScreen();
    moveCursorToTop();
    printf("Rows: %d, Cols: %d, GameState: %d, PlayerX: %d, PlayerY: %d\n", gameData->rows, gameData->cols, gameData->gameState, gameData->playerX, gameData->playerY); //REMOVE THIS LATER
    printMap(map, gameData, symbols);
    printInstructions();

    freeMap(map, gameData);
    free(gameData);
    free(symbols);

    return 0;
}