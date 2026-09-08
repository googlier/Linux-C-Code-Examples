#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int** createMatrix(int rows, int cols) {
    int** matrix = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}

void fillMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % MAX;
        }
    }
}

void printMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void freeMatrix(int** matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

int** transposeMatrix(int** matrix, int rows, int cols) {
    int** transposed = createMatrix(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
    return transposed;
}

int main() {
    srand(time(NULL));

    int rows = 5, cols = 5;
    int** matrix = createMatrix(rows, cols);
    fillMatrix(matrix, rows, cols);

    printf("Original Matrix:\n");
    printMatrix(matrix, rows, cols);

    int** transposed = transposeMatrix(matrix, rows, cols);

    printf("Transposed Matrix:\n");
    printMatrix(transposed, cols, rows);

    freeMatrix(matrix, rows);
    freeMatrix(transposed, cols);

    return 0;
}