#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int instanceCount = 0;

    if (instance == NULL && instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize with a random value
        instanceCount++;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

// Strategy Pattern
typedef struct {
    void (*algorithm)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

void executeStrategy(int strategyIndex) {
    strategies[strategyIndex]();
}

Command command = {executeStrategy};

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory Method Pattern
    factory.createInstance();

    // Using Strategy Pattern
    int strategyIndex = rand() % 2; // Randomly select a strategy
    command.execute(strategyIndex);

    return 0;
}