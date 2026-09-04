#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy strategies[2] = {{strategyA}, {strategyB}};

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

Factory factories[2] = {{createStrategyA}, {createStrategyB}};

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
    printf("Singleton Value: %d\n", instance->value);

    // Strategy Pattern Usage
    int randomStrategy = rand() % 2;
    Strategy* selectedStrategy = strategies[randomStrategy];
    selectedStrategy->execute(instance->value);

    // Factory Pattern Usage
    Factory* selectedFactory = factories[randomStrategy];
    Strategy* strategy = selectedFactory->createStrategy(instance->value);
    strategy->execute(instance->value);

    return 0;
}