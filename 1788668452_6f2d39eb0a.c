#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};

void executeStrategy(int index, int value) {
    if (index >= 0 && index < 2) {
        strategies[index](value);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);
    int value = getValue(singleton);

    int strategyIndex = rand() % 2;
    executeStrategy(strategyIndex, value);

    return 0;
}