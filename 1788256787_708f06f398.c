#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int** create_matrix(int rows, int cols) {
    int** matrix = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}

void fill_matrix(int** matrix, int rows, int cols, int min, int max) {
    srand(time(0));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = min + rand() % (max - min + 1);
        }
    }
}

void print_matrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int sum_matrix(int** matrix, int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

int main() {
    int rows = 3;
    int cols = 3;
    int** matrix = create_matrix(rows, cols);
    fill_matrix(matrix, rows, cols, 1, 10);
    printf("Matrix:\n");
    print_matrix(matrix, rows, cols);
    int sum = sum_matrix(matrix, rows, cols);
    printf("Sum of all elements: %d\n", sum);
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
    return 0;
}