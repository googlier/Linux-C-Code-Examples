#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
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

void strategy1(int value) {
    printf("Strategy 1: Value doubled = %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: Value squared = %d\n", value * value);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(void);
} Factory;

Factory *factory1 = (Factory*)malloc(sizeof(Factory));
Factory *factory2 = (Factory*)malloc(sizeof(Factory));

Strategy* createStrategy1(void) {
    return (Strategy*)malloc(sizeof(Strategy));
}

Strategy* createStrategy2(void) {
    return (Strategy*)malloc(sizeof(Strategy));
}

factory1->createStrategy = createStrategy1;
factory2->createStrategy = createStrategy2;

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = factory1->createStrategy();
    strategy->execute = strategy1;
    strategy->execute(singleton->value);

    strategy = factory2->createStrategy();
    strategy->execute = strategy2;
    strategy->execute(singleton->value);

    free(singleton);
    free(strategy);
    free(factory1);
    free(factory2);

    return 0;
}