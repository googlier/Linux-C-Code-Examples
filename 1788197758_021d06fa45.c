#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int** create_matrix(int rows, int cols) {
    int** matrix = (int**)malloc(rows * sizeof(int*));
    for(int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}

void fill_matrix(int** matrix, int rows, int cols) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

int sum_of_elements(int** matrix, int rows, int cols) {
    int sum = 0;
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

void free_matrix(int** matrix, int rows) {
    for(int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

int main() {
    srand(time(NULL));
    int rows = 5, cols = 5;
    int** matrix = create_matrix(rows, cols);
    fill_matrix(matrix, rows, cols);
    int sum = sum_of_elements(matrix, rows, cols);
    printf("Sum of elements: %d\n", sum);
    free_matrix(matrix, rows);
    return 0;
}