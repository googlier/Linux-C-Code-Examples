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

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    setValue(10);
}

void strategyB() {
    setValue(20);
}

void strategyC() {
    setValue(30);
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));

    Strategy* strategies[] = {strategyA, strategyB, strategyC};
    int randomIndex = rand() % 3;
    executeStrategy(strategies[randomIndex]);

    printf("Value: %d\n", getValue());

    return 0;
}