#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[] = {strategy1, strategy2};
int strategyIndex = 0;

void setStrategy(int index) {
    if (index >= 0 && index < 2) {
        strategyIndex = index;
    }
}

void executeStrategy() {
    strategies[strategyIndex]();
}

int main() {
    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    setStrategy(1);
    executeStrategy();

    setStrategy(0);
    executeStrategy();

    return 0;
}