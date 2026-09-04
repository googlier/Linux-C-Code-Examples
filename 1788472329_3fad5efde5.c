#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: Data = %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: Data = %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void setStrategy() {
    strategyIndex = rand() % 2;
}

void executeStrategy(int data) {
    strategies[strategyIndex](data);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = factory.createInstance();
    singletonInstance->data = 42;

    setStrategy();
    executeStrategy(singletonInstance->data);

    return 0;
}