#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*operation)();
} Strategy;

void strategyA() {
    printf("Strategy A\n");
}

void strategyB() {
    printf("Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void executeStrategy() {
    strategies[strategyIndex++]();
    if (strategyIndex >= 2) strategyIndex = 0;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    executeStrategy();
    executeStrategy();
    return 0;
}