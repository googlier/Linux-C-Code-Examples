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
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    Singleton* instance = getInstance();
    printf("Strategy A: %d\n", instance->value);
}

void strategyB(void) {
    Singleton* instance = getInstance();
    printf("Strategy B: %d\n", instance->value * 2);
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    Strategy strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < 5; i++) {
        int index = rand() % numStrategies;
        executeStrategy(&strategies[index]);
    }

    return 0;
}