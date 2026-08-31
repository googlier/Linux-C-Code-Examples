#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int size;
    int* array;
} Array;

Array* getInstance() {
    static Array instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.size = SIZE;
        instance.array = (int*)malloc(instance.size * sizeof(int));
        for (int i = 0; i < instance.size; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

void printArray() {
    Array* instance = getInstance();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printArray();
    return 0;
}