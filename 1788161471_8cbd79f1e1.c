#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[2] = {
    {strategyA},
    {strategyB}
};

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int value) {
    return &strategies[0];
}

Strategy* createStrategyB(int value) {
    return &strategies[1];
}

Factory factory = {
    .createStrategy = (Strategy* (*)(int))rand % 2 == 0 ? createStrategyA : createStrategyB
};

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    Strategy* strategy = factory.createStrategy(value);
    strategy->execute(value);
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}