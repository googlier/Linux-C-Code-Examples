#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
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

void strategyC(int value) {
    printf("Strategy C: %d\n", value);
}

void performAction(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    // Singleton Pattern
    Singleton* singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern
    Strategy* strategies[] = {strategyA, strategyB, strategyC};
    int randomStrategy = rand() % 3;
    performAction(strategies[randomStrategy], value);

    return 0;
}