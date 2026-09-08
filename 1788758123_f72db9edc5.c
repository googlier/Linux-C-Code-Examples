#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A with value: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B with value: %d\n", x);
}

void executeStrategy(Strategy* strategy, int x) {
    strategy->execute(x);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = rand() % 100;
    printf("Singleton value: %d\n", singletonInstance->value);

    // Strategy Usage
    Strategy strategies[2];
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;

    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], singletonInstance->value);

    return 0;
}