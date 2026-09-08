#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeAddition(int a) {
    printf("Result: %d\n", a + 5);
}

void executeSubtraction(int a) {
    printf("Result: %d\n", a - 3);
}

Strategy* getStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = executeAddition;
    } else {
        strategy->execute = executeSubtraction;
    }
    return strategy;
}

void freeStrategy(Strategy* strategy) {
    if (strategy != NULL) {
        free(strategy);
        strategy = NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = getStrategy(rand() % 2 + 1);
    strategy->execute(singleton->value);

    freeInstance();
    freeStrategy(strategy);

    return 0;
}