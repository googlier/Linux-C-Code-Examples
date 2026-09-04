#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].value = value;
        instances[instanceCount].count = 1;
        instanceCount++;
    } else {
        instances[0].count++;
    }

    return &instances[0];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* instance = getInstance(value);
    printf("Singleton instance count: %d\n", instance->count);

    int selectedStrategy = rand() % strategyCount;
    strategies[selectedStrategy](value);

    return 0;
}