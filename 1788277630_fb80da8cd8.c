#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Factory* factory = createFactory();
    Singleton* singleton = factory->createInstance();
    singleton->value = rand() % 100;

    Strategy* strategy = (choice == 0) ? (Strategy*)strategy1 : (Strategy*)strategy2;
    executeStrategy(strategy, singleton->value);

    free(factory);
    return 0;
}