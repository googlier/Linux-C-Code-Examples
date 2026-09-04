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
    static int created = 0;
    if (created < MAX_INSTANCES) {
        instance.value = rand() % 100;
        created++;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Factory Design Pattern
typedef Strategy* (*StrategyFactory)();

StrategyFactory strategyFactory[2] = {strategyA, strategyB};

Strategy* createStrategy(int type) {
    return strategyFactory[type % 2];
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy* strategy = createStrategy(singleton->value);
    strategy(singleton->value);

    return 0;
}