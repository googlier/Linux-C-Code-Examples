#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

void strategyC(int value) {
    printf("Strategy C: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB, strategyC};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory* createFactory() {
    Factory *factory = (Factory*)malloc(sizeof(Factory));
    factory->createStrategy = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Factory *factory = createFactory();
    Strategy *strategy = factory->createStrategy(value);
    int selectedStrategy = rand() % strategyCount;
    strategies[selectedStrategy](value);
    free(factory);
    return 0;
}