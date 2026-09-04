#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printMatrix(int **matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int** transposeMatrix(int **matrix, int rows, int cols) {
    int **transposed = (int **)malloc(cols * sizeof(int *));
    for (int i = 0; i < cols; i++) {
        transposed[i] = (int *)malloc(rows * sizeof(int));
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
    return transposed;
}

int main() {
    srand(time(NULL));
    int rows = rand() % 5 + 2;
    int cols = rand() % 5 + 2;
    int **matrix = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
    printf("Original Matrix:\n");
    printMatrix(matrix, rows, cols);
    int **transposed = transposeMatrix(matrix, rows, cols);
    printf("Transposed Matrix:\n");
    printMatrix(transposed, cols, rows);
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
    for (int i = 0; i < cols; i++) {
        free(transposed[i]);
    }
    free(transposed);
    return 0;
}