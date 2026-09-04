#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} Factory;

Strategy* createStrategyA() {
    return &strategies[0];
}

Strategy* createStrategyB() {
    return &strategies[1];
}

Factory factories[] = {createStrategyA, createStrategyB};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int data = singleton->data;

    Factory* factory = factories[rand() % 2];
    Strategy* strategy = factory();

    strategy->execute(data);

    return 0;
}