#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Strategy
    Strategy *strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy = (Strategy*) malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*) malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    executeStrategy(strategy, singleton->data);

    free(strategy);
    free(singleton->instance);
    free(singleton);

    return 0;
}