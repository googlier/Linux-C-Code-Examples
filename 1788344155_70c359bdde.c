#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value squared = %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: Value doubled = %d\n", value * 2);
}

void strategyC(int value) {
    printf("Strategy C: Value incremented by 10 = %d\n", value + 10);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy* strategies[3] = {strategyA, strategyB, strategyC};
    int choice = rand() % 3;

    strategies[choice](singletonInstance->value);

    return 0;
}