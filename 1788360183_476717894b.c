#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

void printArray() {
    Singleton* instance = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    printArray();
    return 0;
}