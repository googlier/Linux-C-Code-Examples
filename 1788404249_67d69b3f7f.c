#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Method Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} StrategyFactory;

Strategy* createStrategyA() {
    return &strategies[0];
}

Strategy* createStrategyB() {
    return &strategies[1];
}

StrategyFactory factories[] = {createStrategyA, createStrategyB};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomIndex = rand() % 2;
    Strategy* strategy = factories[randomIndex]();
    strategy->execute(singleton->value);
    return 0;
}