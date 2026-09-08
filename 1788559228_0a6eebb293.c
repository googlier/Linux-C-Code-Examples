#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 1000

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(size * sizeof(int));
        instance->size = size;
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void strategyA(int a, int b) {
    printf("Strategy A: %d * %d = %d\n", a, b, a * b);
}

void strategyB(int a, int b) {
    printf("Strategy B: %d + %d = %d\n", a, b, a + b);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int unused) {
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(int unused) {
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

Factory factoryA = {createStrategyA};
Factory factoryB = {createStrategyB};

int main() {
    Singleton *singleton = getInstance(MAX_ITERATIONS);
    int value = singleton->data[rand() % MAX_ITERATIONS];

    Factory *factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    Strategy *strategy = factory->createStrategy(0);
    strategy->execute(value, value);

    free(singleton->data);
    free(singleton);
    free(strategy);

    return 0;
}