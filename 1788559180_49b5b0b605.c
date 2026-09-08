#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int *data;
    int count;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void fillArray() {
    Singleton *singleton = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        singleton->data[i] = rand() % 100;
    }
    singleton->count = ARRAY_SIZE;
}

void printArray() {
    Singleton *singleton = getInstance();
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    fillArray();
    printArray();
    return 0;
}