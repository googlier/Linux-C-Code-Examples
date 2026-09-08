#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int value) {
    printf("Added value: %d\n", value);
}

void executeSubtract(int value) {
    printf("Subtracted value: %d\n", value);
}

Strategy strategies[2] = {
    {executeAdd},
    {executeSubtract}
};

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyAdd(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeAdd;
    return strategy;
}

Strategy* createStrategySubtract(int value) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeSubtract;
    return strategy;
}

Factory factory = {
    createStrategyAdd,
    createStrategySubtract
};

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int operation = rand() % 2;
    Strategy* strategy = factory.createStrategy[operation](rand() % 50);
    strategy->execute(singleton->value);

    return 0;
}