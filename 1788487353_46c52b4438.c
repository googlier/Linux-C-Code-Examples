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

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

void setStrategy(Strategy* strategy, void (*execute)(int)) {
    strategy->execute = execute;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Strategy strategy;
    if (choice == 0) {
        setStrategy(&strategy, strategyA);
    } else {
        setStrategy(&strategy, strategyB);
    }

    Singleton* instance = getInstance();
    instance->value = rand() % 100;

    strategy.execute(instance->value);

    return 0;
}