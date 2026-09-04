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
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* instance = getInstance();
    printf("Strategy A: Value = %d\n", instance->value);
}

void strategyB() {
    Singleton* instance = getInstance();
    printf("Strategy B: Value = %d\n", instance->value);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(0));
    int selectedStrategy = rand() % strategyCount;
    strategies[selectedStrategy]();
    return 0;
}