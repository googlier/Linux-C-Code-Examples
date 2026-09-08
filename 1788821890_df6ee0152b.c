#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getInstance)();
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->getInstance = getInstance;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeAdd() {
    Singleton* singleton = getInstance();
    printf("Add Strategy: %d\n", singleton->value + 5);
}

void executeSubtract() {
    Singleton* singleton = getInstance();
    printf("Subtract Strategy: %d\n", singleton->value - 3);
}

Strategy* strategyFactory(int operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (operation == 1) {
        strategy->execute = executeAdd;
    } else {
        strategy->execute = executeSubtract;
    }
    return strategy;
}

int main() {
    srand(time(NULL));
    Strategy* strategy = strategyFactory(rand() % 2 + 1);
    strategy->execute();
    free(strategy);
    return 0;
}