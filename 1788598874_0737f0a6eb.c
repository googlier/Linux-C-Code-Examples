#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void strategyC(int data) {
    printf("Strategy C: %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB, strategyC};

// Factory Pattern Implementation
typedef struct {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factory = {
    .createStrategy = strategies[rand() % 3]
};

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Strategy* strategy = factory.createStrategy(instance->data);
    strategy(instance->data);

    return 0;
}