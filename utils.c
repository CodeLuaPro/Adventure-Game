#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <time.h>
#include <stdlib.h>
#include "utils.h"

//converts a character to an integer
int charToInt(char c) {
    return c - '0';
}

// used to copy the map file to the state file
void copyFile(const char *src, const char *dest) {
    int srcFd = open(src, O_RDONLY);
    if (srcFd == -1) {
        write(2, "Error: Could not open source file\n", 35);
        return;
    }

    int destFd = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (destFd == -1) {
        write(2, "Error: Could not create destination file\n", 42);
        close(srcFd);
        return;
    }

    char c;
    
    while ((read(srcFd, &c, 1)) > 0) {
        write(destFd, &c, 1);
    }

    close(srcFd);
    close(destFd);
}

// reads the game data (rows, cols, game state) from the state file and stores it in the GameData struct
void readGameData(const char *filename, GameData *gameData) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        write(2, "Error: Could not open game data file\n", 38);
        return;
    }

    char c;
    int result = 0;
    while (read(fd, &c, 1) > 0 && c != '\n') {
        result = charToInt(c);
    }

    gameData->gameState = result;
    result = 0;

    while (read(fd, &c, 1) > 0 && c != ' ') {
        result = result * 10 + charToInt(c);
    }

    gameData->rows = result;
    result = 0;

    while (read(fd, &c, 1) > 0 && c != '\n') {
        result = result * 10 + charToInt(c);
    }

    gameData->cols = result;

    close(fd);
}

void setForeground(char color)
{
    if(color == 'k') // black
    {
        write(1, "\033[30m", 5);
    }
    else if(color == 'r') // red
    {
        write(1, "\033[31m", 5);
    }
    else if(color == 'g') // green
    {
        write(1, "\033[32m", 5);
    }
    else if(color == 'y') // yellow
    {
        write(1, "\033[33m", 5);
    }
    else if(color == 'b') // blue
    {
        write(1, "\033[34m", 5);
    }
    else if(color == 'm') // magenta
    {
        write(1, "\033[35m", 5);
    }
    else if(color == 'c') // cyan
    {
        write(1, "\033[36m", 5);
    }
    else if(color == 'w') // white
    {
        write(1, "\033[37m", 5);
    }
    else if(color == 't') // reset
    {
        write(1, "\033[39m", 5);
    }
}

void setBackground(char color)
{
    if(color == 'k') // black
    {
        write(1, "\033[40m", 5);
    }
    else if(color == 'r') // red
    {
        write(1, "\033[41m", 5);
    }
    else if(color == 'g') // green
    {
        write(1, "\033[42m", 5);
    }
    else if(color == 'y') // yellow
    {
        write(1, "\033[43m", 5);
    }
    else if(color == 'b') // blue
    {
        write(1, "\033[44m", 5);
    }
    else if(color == 'm') // magenta
    {
        write(1, "\033[45m", 5);
    }
    else if(color == 'c') // cyan
    {
        write(1, "\033[46m", 5);
    }
    else if(color == 'w') // white
    {
        write(1, "\033[47m", 5);
    }
    else if(color == 't') // reset
    {
        write(1, "\033[49m", 5);
    }
}

void clearScreen() {
    write(1, "\033[2J", 4);
}

void moveCursorToTop() {
    write(1, "\033[H", 3);
}

void printInstructions() {
    write(1, "Press w to move UP\n", 20);
    write(1, "Press s to move DOWN\n", 22);
    write(1, "Press a to move LEFT\n", 22);
    write(1, "Press d to move RIGHT\n", 23);
    write(1, "Enter key: ", 12);
}

void disableBuffer()
{
    struct termios mode;

    tcgetattr(0, &mode);
    mode.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(0, TCSANOW, &mode);
}

void enableBuffer()
{
    struct termios mode;

    tcgetattr(0, &mode);
    mode.c_lflag |= (ECHO | ICANON);
    tcsetattr(0, TCSANOW, &mode);
}

void initRandom()
{
    srand(time(NULL));
}

int randomUCP(int low, int high)
{
    int number = -1;

    if(low <= high)
    {
        number = (rand() % (high-low+1)) + low;
    }

    return number;
}

// skips lines in a file
void lseek_to_line(int fd, int line) {
    lseek(fd, 0, SEEK_SET);
    char c;
    int currentLine = 0;
    while (currentLine < line && read(fd, &c, 1) > 0) {
        if (c == '\n') {
            currentLine++;
        }
    }
}

// read the game state from the state file
int readGameState(int fd) {
    lseek_to_line(fd, 0);
    char c;
    int result = 0;
    while (read(fd, &c, 1) > 0 && c != '\n') {
        result = result * 10 + charToInt(c);
    }
    return result;
}

//read the array from the state file and update the map & entity positions
void readArray(int fd, int **map, GameData *gameData) {
    lseek_to_line(fd, 2);
    char c;
    int curRow = 0;
    int curCol = 0;

    while (read(fd, &c, 1) > 0) {
        if (c == '\n') {
            curRow++;
            curCol = 0;
        } else if (c != ' ') {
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
}

// write the map array to the state file
void writeArray(int fd, int **map, GameData *gameData) {
    lseek_to_line(fd, 2);
    for (int i = 0; i < gameData->rows; i++) {
        for (int j = 0; j < gameData->cols; j++) {
            char c = map[i][j] + '0'; // convert int to char
            write(fd, &c, 1);
            if (j < gameData->cols - 1) {
                write(fd, " ", 1);
            }
        }
        if (i < gameData->rows - 1) {
            write(fd, "\n", 1);
        }
    }
}

// write game state to the state file
void writeGameState(int fd, int gameState) {
    lseek_to_line(fd, 0);
    char c = gameState + '0'; // convert int to char
    write(fd, &c, 1);
}

void newSleep(float sec)
{
	struct timespec ts;
	ts.tv_sec = (int) sec;
	ts.tv_nsec = (sec - ((int) sec)) * 1000000000;
	nanosleep(&ts,NULL);
}