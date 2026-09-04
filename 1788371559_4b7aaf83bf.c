#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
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
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

void performStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* instance = getInstance();
    printf("Initial Value: %d\n", getValue(instance));

    setValue(instance, 50);
    printf("Updated Value: %d\n", getValue(instance));

    // Strategy Pattern
    Strategy* strategyAInstance = (Strategy*)malloc(sizeof(Strategy));
    strategyAInstance->execute = strategyA;

    Strategy* strategyBInstance = (Strategy*)malloc(sizeof(Strategy));
    strategyBInstance->execute = strategyB;

    performStrategy(strategyAInstance, getValue(instance));
    performStrategy(strategyBInstance, getValue(instance));

    free(strategyAInstance);
    free(strategyBInstance);

    return 0;
}