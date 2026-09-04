#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

void executeStrategy(int strategyIndex, int value) {
    strategies[strategyIndex].execute(value);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    int strategyIndex = rand() % 2;

    printf("Singleton value: %d\n", singletonInstance->value);
    executeStrategy(strategyIndex, singletonInstance->value);

    return 0;
}