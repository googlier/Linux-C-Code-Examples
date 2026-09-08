#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(SIZE * sizeof(int));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

void fillArray(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* myArray = getInstance();
    fillArray(myArray);
    printArray(myArray);
    freeInstance();
    return 0;
}