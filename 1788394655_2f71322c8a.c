#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singletonArray = NULL;

int* getSingletonArray() {
    if (singletonArray == NULL) {
        singletonArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singletonArray == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
    }
    return singletonArray;
}

void initializeArray(int* array) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void printArray(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = getSingletonArray();
    initializeArray(array);
    printArray(array);
    return 0;
}