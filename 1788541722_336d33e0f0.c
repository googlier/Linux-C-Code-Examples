#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int** create_2d_array(int rows, int cols) {
    int** array = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        array[i] = (int*)malloc(cols * sizeof(int));
    }
    return array;
}

void fill_2d_array(int** array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            array[i][j] = rand() % 100;
        }
    }
}

void print_2d_array(int** array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}

void destroy_2d_array(int** array, int rows) {
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);
}

int main() {
    srand(time(NULL));
    int rows = 5, cols = 5;
    int** array = create_2d_array(rows, cols);
    fill_2d_array(array, rows, cols);
    print_2d_array(array, rows, cols);
    destroy_2d_array(array, rows);
    return 0;
}