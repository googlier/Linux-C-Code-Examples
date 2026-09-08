#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 3);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

void executeStrategy(int index, int value) {
    if (index >= 0 && index < strategyCount) {
        strategies[index](value);
    } else {
        printf("Invalid strategy index\n");
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    setValue(rand() % 100);
    printf("Singleton Value: %d\n", getValue());

    // Strategy Pattern Usage
    executeStrategy(rand() % strategyCount, getValue());

    return 0;
}