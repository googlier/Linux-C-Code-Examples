#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = { getInstance };

// Bridge Pattern
typedef struct {
    int (*operation)();
} Abstraction;

typedef struct {
    int concreteState;
    Abstraction *abstraction;
} RefinedAbstraction;

int bridgeOperation() {
    return ((RefinedAbstraction*)factory.createInstance())->concreteState;
}

int main() {
    srand(time(NULL));
    RefinedAbstraction ra;
    ra.concreteState = 42;
    ra.abstraction = &bridgeOperation;

    printf("Random Singleton Value: %d\n", getInstance()->value);
    printf("Bridge Pattern Output: %d\n", ra.abstraction());

    return 0;
}