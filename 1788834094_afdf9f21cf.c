#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

void strategyC(int value) {
    printf("Strategy C: %d / 2 = %d\n", value, value / 2);
}

// Factory Design Pattern
typedef struct StrategyFactory {
    Strategy strategy;
} StrategyFactory;

StrategyFactory* createStrategy(int choice) {
    StrategyFactory* factory = (StrategyFactory*)malloc(sizeof(StrategyFactory));
    if (choice == 1) {
        factory->strategy = strategyA;
    } else if (choice == 2) {
        factory->strategy = strategyB;
    } else {
        factory->strategy = strategyC;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    StrategyFactory* factory = createStrategy(rand() % 3 + 1);
    factory->strategy(singleton->value);

    free(factory);
    free(singleton);
    return 0;
}