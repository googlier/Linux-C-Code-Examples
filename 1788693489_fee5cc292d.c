#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;
int instance_count = 0;

Singleton* getSingletonInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance_count++;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Factory Pattern
typedef struct {
    Strategy* (*createStrategy)();
} StrategyFactory;

StrategyFactory* getStrategyFactory() {
    static StrategyFactory factory = {
        .createStrategy = (Strategy* (*)(void))rand
    };
    return &factory;
}

int main() {
    srand(time(0));

    Singleton* singleton = getSingletonInstance();
    printf("Singleton Data: %d\n", singleton->data);

    StrategyFactory* factory = getStrategyFactory();
    Strategy* strategy = strategies[factory->createStrategy() % strategy_count];
    strategy->execute();

    free(singleton);

    return 0;
}