#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int initialized = 0;
    if (!initialized) {
        instance[0].value = rand() % 100;
        initialized = 1;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int x) {
    printf("Operation A: %d\n", x);
}

void operationB(int x) {
    printf("Operation B: %d\n", x);
}

void operationC(int x) {
    printf("Operation C: %d\n", x);
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

StrategyFactory strategyFactory = {
    .createStrategy = NULL
};

void initializeFactory() {
    srand(time(NULL));
    int choice = rand() % 3;
    switch (choice) {
        case 0:
            strategyFactory.createStrategy = operationA;
            break;
        case 1:
            strategyFactory.createStrategy = operationB;
            break;
        case 2:
            strategyFactory.createStrategy = operationC;
            break;
    }
}

Strategy* createStrategy(int param) {
    return strategyFactory.createStrategy(param);
}

int main() {
    initializeFactory();
    Singleton* singleton = getInstance();
    Strategy* strategy = createStrategy(singleton->value);
    strategy->operation(singleton->value);
    return 0;
}