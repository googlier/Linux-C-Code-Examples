#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    
    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data processed as %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data processed as %d\n", data + 10);
}

Strategy* getStrategy(int choice) {
    Strategy* strategy;
    strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    return strategy;
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory* getFactory() {
    Factory* factory;
    factory = (Factory*)malloc(sizeof(Factory));
    factory->createStrategy = getStrategy;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Strategy* strategy = factory->createStrategy(rand() % 2 + 1);
    int data = getInstance()->data;
    strategy->execute(data);
    free(factory);
    free(strategy);
    return 0;
}