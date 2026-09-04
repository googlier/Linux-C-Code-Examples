#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* singleton_array = NULL;

int* getSingletonArray() {
    if (singleton_array == NULL) {
        singleton_array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singleton_array == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_array[i] = rand() % 100;
        }
    }
    return singleton_array;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = getSingletonArray();
    printArray(array, ARRAY_SIZE);
    return 0;
}