#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int*);

void strategyA(int *value) {
    *value *= 2;
}

void strategyB(int *value) {
    *value += 10;
}

void executeStrategy(Strategy strategy, int *value) {
    strategy(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int value = singleton->value;
    executeStrategy(strategyA, &value);
    printf("Strategy A Result: %d\n", value);

    executeStrategy(strategyB, &value);
    printf("Strategy B Result: %d\n", value);

    return 0;
}