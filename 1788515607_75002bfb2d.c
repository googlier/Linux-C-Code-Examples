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
        instanceCount++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Strategy Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Strategy A Executed\n");
}

void strategyB() {
    printf("Strategy B Executed\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void changeStrategy() {
    strategyIndex = (strategyIndex + 1) % 2;
}

void executeStrategy() {
    strategies[strategyIndex]();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    changeStrategy();
    executeStrategy();

    changeStrategy();
    executeStrategy();

    return 0;
}