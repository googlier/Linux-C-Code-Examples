#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

void strategyC(void) {
    printf("Executing strategy C\n");
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(void);
} StrategyFactory;

Strategy* createStrategyA(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

Strategy* createStrategyC(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyC;
    return strategy;
}

StrategyFactory* getStrategyFactory(void) {
    static StrategyFactory factory;
    factory.createStrategy = (Strategy* (*)(void))rand() % 3 == 0 ? createStrategyA : 
                            (rand() % 3 == 1 ? createStrategyB : createStrategyC);
    return &factory;
}

int main(void) {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    StrategyFactory* factory = getStrategyFactory();
    Strategy* strategy = factory->createStrategy();
    strategy->execute();

    return 0;
}