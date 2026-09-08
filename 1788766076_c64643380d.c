#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    return &strategies[0];
}

Strategy* createStrategyB(int data) {
    return &strategies[1];
}

Factory factory = { createStrategyA, createStrategyB };

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int data = singleton->data;

    int strategyChoice = rand() % 2;
    Strategy* strategy = factory.createStrategy(strategyChoice);
    strategy->execute(data);

    return 0;
}