#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

Strategy* getStrategy(int type) {
    if (type == 1) {
        return (Strategy*)strategyA;
    } else {
        return (Strategy*)strategyB;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getSingletonInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy* strategy = getStrategy(rand() % 2 + 1);
    strategy(singletonInstance->value);

    return 0;
}