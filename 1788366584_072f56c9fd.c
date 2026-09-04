#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int** createMatrix(int size) {
    int** matrix = (int**)malloc(size * sizeof(int*));
    for (int i = 0; i < size; i++) {
        matrix[i] = (int*)malloc(size * sizeof(int));
    }
    return matrix;
}

void fillMatrix(int** matrix, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void printMatrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transposeMatrix(int** matrix, int** transpose, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int** matrix = createMatrix(SIZE);
    int** transpose = createMatrix(SIZE);

    fillMatrix(matrix, SIZE);
    printMatrix(matrix, SIZE);

    transposeMatrix(matrix, transpose, SIZE);
    printMatrix(transpose, SIZE);

    for (int i = 0; i < SIZE; i++) {
        free(matrix[i]);
        free(transpose[i]);
    }
    free(matrix);
    free(transpose);

    return 0;
}