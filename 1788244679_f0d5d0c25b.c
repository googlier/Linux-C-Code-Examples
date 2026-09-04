#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.instance = &instance;
    return instance.instance;
}

// Strategy Pattern
typedef void (*Strategy)(int*);

void strategyA(int* data) {
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] *= 2;
    }
}

void strategyB(int* data) {
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] += 5;
    }
}

void context(Strategy strategy, int* data) {
    strategy(data);
}

int main() {
    srand(time(NULL));
    int data[MAX_SIZE];

    // Initialize data with random values
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = 42;

    // Strategy Pattern Usage
    context(strategyA, data);

    // Print result
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", data[i]);
    }

    return 0;
}