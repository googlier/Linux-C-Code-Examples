#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    Singleton* instance = getInstance();
    printf("Strategy A: Value = %d\n", instance->value);
}

void strategyB() {
    Singleton* instance = getInstance();
    printf("Strategy B: Value = %d\n", instance->value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int strategyIndex = rand() % strategyCount;
    strategies[strategyIndex].execute();
    return 0;
}