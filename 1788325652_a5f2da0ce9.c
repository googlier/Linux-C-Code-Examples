#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

Strategy* createStrategyA() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory* getFactory(int choice) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (choice == 1) {
        factory->createStrategy = createStrategyA;
    } else {
        factory->createStrategy = createStrategyB;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % 2 + 1;
    Factory* factory = getFactory(choice);
    Strategy* strategy = factory->createStrategy(singleton->value);
    strategy->execute(singleton->value);

    free(singleton);
    free(strategy);
    free(factory);

    return 0;
}