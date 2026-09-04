#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = 42;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

void executeStrategy(Strategy* strategy) {
    strategy->operation();
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Strategy* strategy;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = operationA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = operationB;
    }

    Singleton* singleton = getInstance();
    printf("Singleton Instance Value: %d\n", singleton->instance);

    executeStrategy(strategy);

    free(strategy);
    free(singleton);

    return 0;
}