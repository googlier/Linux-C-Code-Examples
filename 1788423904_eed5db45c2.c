#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int** create_2d_array(int rows, int cols) {
    int** array = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        array[i] = (int*)malloc(cols * sizeof(int));
    }
    return array;
}

void fill_array(int** array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            array[i][j] = rand() % MAX_NUM;
        }
    }
}

void print_array(int** array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}

void transpose_array(int** array, int** transpose, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transpose[j][i] = array[i][j];
        }
    }
}

int main() {
    srand(time(0));

    int rows = 3, cols = 4;
    int** original = create_2d_array(rows, cols);
    int** transpose = create_2d_array(cols, rows);

    fill_array(original, rows, cols);
    printf("Original Array:\n");
    print_array(original, rows, cols);

    transpose_array(original, transpose, rows, cols);
    printf("Transposed Array:\n");
    print_array(transpose, cols, rows);

    for (int i = 0; i < rows; i++) {
        free(original[i]);
    }
    free(original);

    for (int i = 0; i < cols; i++) {
        free(transpose[i]);
    }
    free(transpose);

    return 0;
}