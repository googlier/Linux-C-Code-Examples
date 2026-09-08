#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int (*execute)(int, int)) {
    strategy->execute = execute;
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createAddStrategy(int data) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    setStrategy(strategy, add);
    return strategy;
}

Strategy* createSubtractStrategy(int data) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    setStrategy(strategy, subtract);
    return strategy;
}

Factory* getFactory(int type) {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createStrategy = (Strategy* (*)(int))(type == 1 ? createAddStrategy : createSubtractStrategy);
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory(rand() % 2 + 1);
    Strategy* strategy = factory->createStrategy(rand() % 100);

    int result = strategy->execute(rand() % 100, rand() % 100);

    printf("Result: %d\n", result);

    return 0;
}