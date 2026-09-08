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

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)(Singleton*);
} Factory;

void createSingleton(Singleton* instance) {
    instance->value = rand() % 100;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = createSingleton;
    return factory;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* createStrategyAdd() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = add;
    return strategy;
}

Strategy* createStrategySubtract() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = subtract;
    return strategy;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Method Pattern
    Factory* factory = createFactory();
    Singleton anotherInstance;
    factory->createInstance(&anotherInstance);
    printf("Factory Instance Value: %d\n", anotherInstance.value);
    free(factory);

    // Strategy Pattern
    Strategy* addStrategy = createStrategyAdd();
    Strategy* subtractStrategy = createStrategySubtract();
    int resultAdd = addStrategy->execute(5, 3);
    int resultSubtract = subtractStrategy->execute(5, 3);
    printf("Add Result: %d\n", resultAdd);
    printf("Subtract Result: %d\n", resultSubtract);
    free(addStrategy);
    free(subtractStrategy);

    return 0;
}