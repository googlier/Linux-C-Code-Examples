#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*fetchData)();
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = rand() % 100;
        singletonInstance->fetchData = fetchData;
    }
    return singletonInstance;
}

int fetchData() {
    Singleton* instance = getInstance();
    return instance->data;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)();
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = {
    {add},
    {subtract}
};

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} StrategyFactory;

Strategy* createAddStrategy() {
    return &strategies[0];
}

Strategy* createSubtractStrategy() {
    return &strategies[1];
}

StrategyFactory factory = {
    createAddStrategy,
    createSubtractStrategy
};

int main() {
    srand(time(NULL));

    Strategy* strategy = factory.createAddStrategy();
    int a = rand() % 100;
    int b = rand() % 100;
    printf("Result of addition: %d\n", strategy->execute(a, b));

    strategy = factory.createSubtractStrategy();
    printf("Result of subtraction: %d\n", strategy->execute(a, b));

    printf("Random number from Singleton: %d\n", fetchData());

    return 0;
}