#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* Singleton_getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

void printArray(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = Singleton_getInstance();
    printArray(instance);
    return 0;
}