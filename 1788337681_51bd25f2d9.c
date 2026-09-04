#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int* getInstance() {
    if (instance == 0) {
        static int singletonInstance = 42;
        instance = 1;
        return &singletonInstance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int getRandomStrategyIndex() {
    return rand() % strategyCount;
}

void executeRandomStrategy() {
    int index = getRandomStrategyIndex();
    strategies[index]();
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int* singletonInstance = getInstance();
    if (singletonInstance != NULL) {
        printf("Singleton instance value: %d\n", *singletonInstance);
    } else {
        printf("Singleton instance already created\n");
    }

    executeRandomStrategy();

    return 0;
}