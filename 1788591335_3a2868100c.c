#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data[SIZE];
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.index = 0;
        initialized = 1;
    }

    return &instance;
}

int getNextValue() {
    Singleton* instance = getInstance();
    int value = instance->data[instance->index];
    instance->index = (instance->index + 1) % SIZE;
    return value;
}

int main() {
    srand(time(NULL));

    printf("Random Values:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", getNextValue());
    }

    return 0;
}