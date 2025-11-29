#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MINES 5

char board[SIZE][SIZE];      // board with mines & numbers
char display[SIZE][SIZE];    // what the user sees

void initBoards() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '0';
            display[i][j] = '*';
        }
    }
}

void placeMines() {
    int count = 0;
    while (count < MINES) {
        int r = rand() % SIZE;
        int c = rand() % SIZE;
        if (board[r][c] != 'M') {
            board[r][c] = 'M';
            count++;
        }
    }
}

int countMines(int r, int c) {
    int mines = 0;
    for (int i = r - 1; i <= r + 1; i++) {
        for (int j = c - 1; j <= c + 1; j++) {
            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && board[i][j] == 'M')
                mines++;
        }
    }
    return mines;
}

void fillNumbers() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != 'M') {
                board[i][j] = countMines(i, j) + '0';
            }
        }
    }
}

void printDisplay() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", display[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initBoards();
    placeMines();
    fillNumbers();

    int safeCells = SIZE * SIZE - MINES;
    int r, c;

    while (1) {
        printDisplay();

        printf("\nEnter row and column (0-%d): ", SIZE - 1);
        scanf("%d %d", &r, &c);

        if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        if (board[r][c] == 'M') {
            printf("\n?? You hit a mine! Game Over.\n");
            break;
        }

        display[r][c] = board[r][c];
        safeCells--;

        if (safeCells == 0) {
            printf("\n?? You cleared all safe cells! YOU WIN!\n");
            break;
        }
    }

    printf("\nFinal Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}
