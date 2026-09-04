#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance.value = rand();
        instanceCount++;
    }

    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    int randomValue = singletonInstance->value;

    int randomStrategy = rand() % 2;
    strategies[randomStrategy].execute(randomValue);

    return 0;
}