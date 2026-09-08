#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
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
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy
    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.operation = operationA;
    } else {
        strategy.operation = operationB;
    }
    executeStrategy(&strategy);

    return 0;
}