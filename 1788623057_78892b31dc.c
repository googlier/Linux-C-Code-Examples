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
typedef void (*Strategy)(int*);

void strategyA(int* value) {
    *value += 10;
}

void strategyB(int* value) {
    *value *= 2;
}

void context(int* value, Strategy strategy) {
    strategy(value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    printf("Initial Value: %d\n", value);

    Strategy strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    context(&value, strategy);

    printf("Modified Value: %d\n", value);

    Singleton* instance = getInstance();
    instance->value = value;

    printf("Singleton Value: %d\n", instance->value);

    return 0;
}