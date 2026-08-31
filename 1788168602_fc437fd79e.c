#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    Strategy* strategy;
    if (choice == 1) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = strategyB;
    }
    return strategy;
}

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->value = rand() % 100;
    }
    return singletonInstance;
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    Strategy* strategy = getStrategy(choice);
    strategy->operation();

    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);

    return 0;
}