#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void freeInstance() {
    Singleton *instance = getInstance(0);
    free(instance);
    instance = NULL;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Singleton *singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);
    freeInstance();

    // Strategy usage
    Strategy *strategy;
    int randomStrategy = rand() % 2;
    if (randomStrategy == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    int randomData = rand() % 100;
    executeStrategy(strategy, randomData);

    free(strategy);

    return 0;
}