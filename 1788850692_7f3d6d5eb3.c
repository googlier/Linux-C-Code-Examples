#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory(int (*createInstance)()) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = createInstance;
    return factory;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory
    Factory* factory = createFactory(getInstance);
    Singleton* factoryInstance = factory->createInstance();
    printf("Factory Singleton Value: %d\n", factoryInstance->value);

    // Strategy
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeStrategy;
    executeStrategy(strategy);

    free(factory);
    free(strategy);

    return 0;
}