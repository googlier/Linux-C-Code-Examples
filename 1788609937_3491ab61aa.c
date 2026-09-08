#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void destroy_array(void* array) {
    free(array);
}

void fill_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int find_max(void* array, int size) {
    int* arr = (int*)array;
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int* array = create_array(SIZE);
    fill_array(array, SIZE);
    int max = find_max(array, SIZE);
    printf("Max value in array: %d\n", max);
    destroy_array(array);
    return 0;
}