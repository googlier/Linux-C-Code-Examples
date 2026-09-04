#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

void strategyC(int value) {
    printf("Executing strategy C with value: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Strategy* strategies[3] = {strategyA, strategyB, strategyC};
    Strategy* selectedStrategy = strategies[rand() % 3];

    Singleton* singletonInstance = getInstance();
    singletonInstance->data = rand() % 100;

    printf("Selected Strategy: ");
    executeStrategy(selectedStrategy, singletonInstance->data);

    return 0;
}