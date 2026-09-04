#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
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

Strategy strategies[2] = { { operationA }, { operationB } };

void executeStrategy(int value, int strategyIndex) {
    strategies[strategyIndex].operation(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getSingletonInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int value = rand() % 100;
    int strategyIndex = rand() % 2;
    executeStrategy(value, strategyIndex);

    return 0;
}