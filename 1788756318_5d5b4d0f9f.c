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
    void (*operation)(int);
} Strategy;

void operationA(int value) {
    printf("Operation A: %d\n", value);
}

void operationB(int value) {
    printf("Operation B: %d\n", value);
}

void setStrategy(Strategy* strategy, void (*operation)(int)) {
    strategy->operation = operation;
}

void executeStrategy(Strategy* strategy, int value) {
    if (strategy->operation != NULL) {
        strategy->operation(value);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Strategy strategy;
    setStrategy(&strategy, operationA);

    int randomValue = rand() % 100;
    executeStrategy(&strategy, randomValue);

    setStrategy(&strategy, operationB);
    executeStrategy(&strategy, randomValue);

    return 0;
}