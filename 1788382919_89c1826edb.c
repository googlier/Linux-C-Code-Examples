#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* create_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_NUM;
    }
    return array;
}

int find_max(int* array, int size) {
    if (array == NULL || size <= 0) {
        return -1;
    }
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    int size = 10;
    int* array = (int*)create_random_array(size);
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    int max = find_max(array, size);
    if (max != -1) {
        printf("Maximum element in the array: %d\n", max);
    } else {
        printf("Invalid array or size\n");
    }
    free(array);
    return 0;
}