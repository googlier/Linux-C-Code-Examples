#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data + 10);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategy1(int data) {
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategy1;
    return strategy;
}

Strategy* createStrategy2(int data) {
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategy2;
    return strategy;
}

Factory factory1 = {createStrategy1};
Factory factory2 = {createStrategy2};

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory *factory = (rand() % 2) ? &factory1 : &factory2;
    Strategy *strategy = factory->createStrategy(singleton->data);
    strategy->execute(singleton->data);

    free(singleton);
    free(strategy);

    return 0;
}