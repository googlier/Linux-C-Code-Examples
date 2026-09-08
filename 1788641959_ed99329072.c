#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* createRandomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void displayArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = (int*)createRandomArray(ARRAY_SIZE);
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    displayArray(array, ARRAY_SIZE);
    free(array);
    return 0;
}