#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void setStrategy(Strategy *strategy, int data) {
    if (data == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
}

// Factory Design Pattern
typedef struct Factory {
    Strategy *strategy;
} Factory;

Factory* createFactory(int type) {
    Factory *factory = (Factory*)malloc(sizeof(Factory));
    factory->strategy = (Strategy*)malloc(sizeof(Strategy));
    setStrategy(factory->strategy, type);
    return factory;
}

int main() {
    Singleton *singleton = getInstance();
    singleton->value = 42;

    Factory *factoryA = createFactory(0);
    factoryA->strategy->execute(singleton->value);

    Factory *factoryB = createFactory(1);
    factoryB->strategy->execute(singleton->value);

    free(factoryA->strategy);
    free(factoryA);
    free(factoryB->strategy);
    free(factoryB);
    free(singleton);

    return 0;
}