#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printMatrix(int matrix[][3], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void shuffleMatrix(int matrix[][3], int rows) {
    srand(time(NULL));
    for (int i = rows - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        for (int k = 0; k < 3; k++) {
            int temp = matrix[i][k];
            matrix[i][k] = matrix[j][k];
            matrix[j][k] = temp;
        }
    }
}

int main() {
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int rows = sizeof(matrix) / sizeof(matrix[0]);

    shuffleMatrix(matrix, rows);
    printMatrix(matrix, rows);

    return 0;
}