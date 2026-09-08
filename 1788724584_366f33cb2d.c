#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern
typedef struct {
    int data[ARRAY_SIZE];
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void initSingleton() {
    Singleton* instance = getInstance();
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
    instance->index = 0;
}

int getNextRandom() {
    Singleton* instance = getInstance();
    if (instance->index >= ARRAY_SIZE) {
        initSingleton();
    }
    return instance->data[instance->index++];
}

int main() {
    initSingleton();
    for (int i = 0; i < 20; i++) {
        printf("%d ", getNextRandom());
    }
    printf("\n");
    return 0;
}