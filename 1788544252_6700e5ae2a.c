#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % SIZE;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int a) {
    return a * 2;
}

int strategyB(int a) {
    return a + 5;
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Strategy* createStrategyA() {
    Strategy *s = (Strategy*) malloc(sizeof(Strategy));
    s->execute = strategyA;
    return s;
}

Strategy* createStrategyB() {
    Strategy *s = (Strategy*) malloc(sizeof(Strategy));
    s->execute = strategyB;
    return s;
}

Factory factoryA = {createStrategyA};
Factory factoryB = {createStrategyB};

int main() {
    srand(time(NULL));
    Factory *f = (rand() % 2) ? &factoryA : &factoryB;
    Strategy *s = f->createStrategy();
    Singleton *inst = getInstance();
    int result = s->execute(inst->data);
    printf("Result: %d\n", result);
    return 0;
}