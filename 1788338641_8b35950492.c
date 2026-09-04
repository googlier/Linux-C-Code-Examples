#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void fill_array(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

int find_max(int *array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    int array[ARRAY_SIZE];
    fill_array(array, ARRAY_SIZE);
    int max = find_max(array, ARRAY_SIZE);
    printf("Max element: %d\n", max);
    return 0;
}