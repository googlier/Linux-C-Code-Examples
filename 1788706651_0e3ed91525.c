#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {getInstance};

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = factory.createInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    int strategyIndex = rand() % 2;
    strategies[strategyIndex]();

    return 0;
}