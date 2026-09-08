#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(SIZE * sizeof(int));
        srand(time(0));
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
    }
    return &instance;
}

void printArray() {
    Singleton* instance = getInstance();
    printf("Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    printArray();
    return 0;
}