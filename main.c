#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/wait.h>
#include "main.h"


int main(int argc, char *argv[]) {
    int mapFd;
    int stateFd;

    int wolfWin = 0;
    int snakeWin = 0;

    initRandom();

    if (argc != 2) {
        write(2, "Usage: ./escape <map_file>\n", 28);
        
        return 1;
    }

    if ((stateFd = open("state.txt", O_RDONLY | O_CREAT, 0644)) == -1) {
        write(2, "Error: Could not open state file\n", 34);
        close(stateFd);
        return 1;
    }

    if ((mapFd = open(argv[1], O_RDONLY)) == -1) {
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

    IntValues *intValues = (IntValues*)malloc(sizeof(IntValues));
    intValues->empty = 0;
    intValues->wall = 1;
    intValues->player = 2;
    intValues->goal = 3;
    intValues->snake = 4;
    intValues->wolf = 5;

    copyFile(argv[1], "state.txt");

    readGameData(argv[1], gameData);

    int **map = createMap(argv[1], gameData);

    clearScreen();
    moveCursorToTop();
    printMap(map, gameData, symbols);
    printInstructions();


    int snakePID = fork();
    int wolfPID = -2;

    if (snakePID < 0) {
        write(2, "Snake process could not be created\n", 36);
        freeMap(map, gameData);
        free(gameData);
        free(symbols);
        free(intValues);
        return 1;
    }
    else if (snakePID > 0) {
        wolfPID = fork();
    }

    if (wolfPID == -1) { 
        write(2, "Wolf process could not be created\n", 35);
        freeMap(map, gameData);
        free(gameData);
        free(symbols);
        free(intValues);
        return 1;
    }

    while (gameData->gameState == 0) {
        
        //parent process (player)
        if (snakePID > 0 && wolfPID > 0) {
            stateFd = open("state.txt", O_RDWR);

            char input = readInput();
            // lock state file & read game state from file
            flock(stateFd, LOCK_EX);
            gameData->gameState = readGameState(stateFd);

            if (gameData->gameState == 0) {
                readArray(stateFd, map, gameData);

                int validMove = checkInput(input, gameData, map);
                if (validMove) {
                    updateCells(map, gameData->playerX, gameData->playerY, gameData->newPlayerX, gameData->newPlayerY, intValues->player);
                    gameData->playerX = gameData->newPlayerX;
                    gameData->playerY = gameData->newPlayerY;
                }

                if (gameData->playerX == gameData->goalX && gameData->playerY == gameData->goalY) {
                    gameData->gameState = 1;
                }

                clearScreen();
                moveCursorToTop();
                printMap(map, gameData, symbols);
                printInstructions();

                // write new data to state file & unlock file
                writeArray(stateFd, map, gameData);
                writeGameState(stateFd, gameData->gameState);
            
            }
            
            flock(stateFd, LOCK_UN);
            close(stateFd);
        }

        if (snakePID == 0) {
            stateFd = open("state.txt", O_RDWR);
            newSleep(2);
            flock(stateFd, LOCK_EX);
            gameData->gameState = readGameState(stateFd);
            if (gameData->gameState == 0) {
                readArray(stateFd, map, gameData);
                
                int snakeMove = 0;
                snakeWin = checkLossSnake(gameData, map);
                if (snakeWin == 0) {
                    snakeMove = moveSnake(gameData, map, intValues);
                }
                else {
                    gameData->gameState = 2;
                }

                if (snakeMove || snakeWin) {
                    updateCells(map, gameData->snakeX, gameData->snakeY, gameData->newSnakeX, gameData->newSnakeY, intValues->snake);
                    gameData->snakeX = gameData->newSnakeX;
                    gameData->snakeY = gameData->newSnakeY;
                }

                clearScreen();
                moveCursorToTop();
                printMap(map, gameData, symbols);
                printInstructions();

                writeArray(stateFd, map, gameData);
                writeGameState(stateFd, gameData->gameState);
            }
            flock(stateFd, LOCK_UN);
            close(stateFd);

        }

        if (wolfPID == 0) {
            stateFd = open("state.txt", O_RDWR);
            newSleep(1);
            flock(stateFd, LOCK_EX);
            gameData->gameState = readGameState(stateFd);
            if (gameData->gameState == 0) {
                readArray(stateFd, map, gameData);
                
                int wolfMove = 0;
                wolfWin = checkLossWolf(gameData, map);
                if (wolfWin == 0) {
                    wolfMove = moveWolf(gameData, map, intValues);
                }
                else {
                    gameData->gameState = 2;
                }

                if (wolfMove || wolfWin) {
                    updateCells(map, gameData->wolfX, gameData->wolfY, gameData->newWolfX, gameData->newWolfY, intValues->wolf);
                    gameData->wolfX = gameData->newWolfX;
                    gameData->wolfY = gameData->newWolfY;
                }
                    
                clearScreen();
                moveCursorToTop();
                printMap(map, gameData, symbols);
                printInstructions();

                writeArray(stateFd, map, gameData);
                writeGameState(stateFd, gameData->gameState);
            }
            flock(stateFd, LOCK_UN);
            close(stateFd);

        }
    }

    stateFd = open("state.txt", O_RDONLY);
    flock(stateFd, LOCK_EX);
    readArray(stateFd, map, gameData);
    flock(stateFd, LOCK_UN);
        
    if (gameData->gameState == 1) {
        clearScreen();
        moveCursorToTop();
        printMap(map, gameData, symbols);
        printInstructions();
        write(1, "\nYou have reached the goal.\n", 29);
    }
    else if (gameData->gameState == 2) {
        
        if (wolfWin && gameData->newWolfX == gameData->playerX && gameData->newWolfY == gameData->playerY) {
            clearScreen();
            moveCursorToTop();
            printMap(map, gameData, symbols);
            printInstructions();
            write(1, "\nThe wolf bit the player.\n", 27);
            write(1, "Press any key to quit.\n", 24);
        }
        else if (snakeWin && gameData->newSnakeX == gameData->playerX && gameData->newSnakeY == gameData->playerY) {
            clearScreen();
            moveCursorToTop();
            printMap(map, gameData, symbols);
            printInstructions();
            write(1, "\nThe snake bit the player.\n", 28);
            write(1, "Press any key to quit.\n", 24);
        }
        // else {
        //     write(1, "\nYou died.\n", 12);
        // }
        
    }

    int status;

    while (wait(&status) > 0);

    close(stateFd);
    freeMap(map, gameData);
    free(gameData);
    free(symbols);
    free(intValues);

    return 0;
}