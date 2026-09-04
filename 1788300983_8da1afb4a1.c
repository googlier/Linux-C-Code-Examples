#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize data to a random number between 0 and 99
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: Data doubled: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data tripled: %d\n", data * 3);
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    int data = instance->data;

    Strategy strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2; // Randomly select a strategy
    strategies[strategyIndex](data);

    free(instance);
    return 0;
}