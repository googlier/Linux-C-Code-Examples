#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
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
    void* array = create_array(ARRAY_SIZE);
    fill_array(array, ARRAY_SIZE);
    int max = find_max(array, ARRAY_SIZE);
    printf("Max value: %d\n", max);
    free(array);
    return 0;
}