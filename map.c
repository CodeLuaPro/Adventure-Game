#include "map.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

// read the map from the file and create a 2d array. Set entity positions in GameData as well
int **createMap(char *filename, GameData *gameData) {
    int **map = (int**)malloc(gameData->rows * sizeof(int*));
    for (int i = 0; i < gameData->rows; i++) {
        map[i] = (int*)malloc(gameData->cols * sizeof(int));
    }

    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        write(2, "Error: Could not open map file\n", 32);
        return map;
    }

    int curRow = 0;
    int curCol = 0;
    char c;

    // skip first 2 lines of file
    while (read(fd, &c, 1) > 0 && c != '\n');
    while (read(fd, &c, 1) > 0 && c != '\n');

    //read until the end of file
    while (read(fd, &c, 1) > 0) {
        // if \n is encountered, move to next row and reset column
        if (c == '\n') {
            curRow++;
            curCol = 0;
        } else if (c != ' ') { // skip all spaces
            int num = charToInt(c);
            map[curRow][curCol] = num;
            switch (num) {
                case 2:
                    gameData->playerY = curRow;
                    gameData->playerX = curCol;
                    break;
                case 3:
                    gameData->goalY = curRow;
                    gameData->goalX = curCol;
                    break;
                case 4:
                    gameData->snakeY = curRow;
                    gameData->snakeX = curCol;
                    break;
                case 5:
                    gameData->wolfY = curRow;
                    gameData->wolfX = curCol;
                    break;
                default:
                    break;
            }
            curCol++;
        }
    }
    close(fd);

    return map;
}

// frees the memory allocated for the map
void freeMap(int **map, GameData *gameData) {
    for (int i = 0; i < gameData->rows; i++) {
        free(map[i]);
    }
    free(map);
}

// prints the map using pre-defined symbols for each entity
void printMap(int **map, GameData *gameData, Symbols *symbols) {

    //write top border
    for (int i = 0; i < gameData->cols+2; i++) {
        write(1, (char*)&symbols->border, 1);
    }
    write(1, "\n", 1);

    for (int i = 0; i < gameData->rows; i++) {

        for (int j = 0; j < gameData->cols+2; j++) { //cols + 2 for borders on each side
            if (j == 0) {
                write(1, (char*)&symbols->border, 1);
            } else if (j == gameData->cols+1) {
                write(1, (char*)&symbols->border, 1);
                write(1, "\n", 1);
            } else {
                char c;
                switch (map[i][j-1]) {
                    case 0:
                        c = symbols->empty;
                        break;
                    case 1:
                        c = symbols->wall;
                        break;
                    case 2:
                        c = symbols->player;
                        
                        break;
                    case 3:
                        c = symbols->goal;
                        break;
                    case 4:
                        c = symbols->snake;
                        break;
                    case 5:
                        c = symbols->wolf;
                        break;
                    default:
                        c = symbols->empty;
                }
                if (map[i][j-1] == 1) {
                    setBackground('w');
                }
                
                write(1, &c, 1);
                setBackground('t');
            }
        }
        
    }

    for (int i = 0; i < gameData->cols+2; i++) {
        write(1, (char*)&symbols->border, 1);
    }
    write(1, "\n", 1);
}

// swap the values of two cells in the map. Used for moving entities around the map
void updateCells(int **map, int oldX, int oldY, int newX, int newY, int replacement) {
    map[oldY][oldX] = 0;
    map[newY][newX] = replacement;
}