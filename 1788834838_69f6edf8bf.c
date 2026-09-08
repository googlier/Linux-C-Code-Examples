#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)(int data);
} Factory;

Factory factory = {getInstance};

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = factory.createInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    int strategyIndex = rand() % 2;
    Strategy strategy = strategies[strategyIndex];
    strategy(data);

    return 0;
}