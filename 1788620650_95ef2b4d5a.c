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

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A with value: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B with value: %d\n", x);
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(void);
} StrategyFactory;

Strategy* createStrategyA(void) {
    Strategy* strategy = malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(void) {
    Strategy* strategy = malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

StrategyFactory* getStrategyFactory(void) {
    static StrategyFactory factory;
    factory.createStrategy = strategyA; // Randomly choose strategyA or strategyB
    if (rand() % 2 == 0) {
        factory.createStrategy = strategyA;
    } else {
        factory.createStrategy = strategyB;
    }
    return &factory;
}

int main() {
    srand(time(NULL));
    StrategyFactory* factory = getStrategyFactory();
    Strategy* strategy = factory->createStrategy();
    int value = rand() % 100;
    strategy->execute(value);
    free(strategy);
    return 0;
}