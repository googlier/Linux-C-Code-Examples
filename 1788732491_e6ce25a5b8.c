#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeStrategyA(int num) {
    printf("Executing Strategy A: %d\n", num * 2);
}

void executeStrategyB(int num) {
    printf("Executing Strategy B: %d\n", num + 5);
}

Strategy* createStrategyA() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeStrategyA;
    return strategy;
}

Strategy* createStrategyB() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeStrategyB;
    return strategy;
}

int main() {
    srand(time(0));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    // Create random strategy
    Strategy* strategy = (rand() % 2 == 0) ? createStrategyA() : createStrategyB();

    // Execute strategy
    strategy->execute(singleton->value);

    // Clean up
    free(singleton);
    free(strategy);

    return 0;
}