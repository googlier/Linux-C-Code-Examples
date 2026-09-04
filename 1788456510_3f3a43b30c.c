#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* getFactoryInstance() {
    static Factory factory = {getSingletonInstance};
    return &factory;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* instance = getSingletonInstance();
    printf("Strategy A: Value = %d\n", instance->value);
}

void strategyB() {
    Singleton* instance = getSingletonInstance();
    printf("Strategy B: Value = %d\n", instance->value * 2);
}

Strategy strategies[2] = { {strategyA}, {strategyB} };

int main() {
    srand(time(NULL));
    Factory* factory = getFactoryInstance();
    Strategy* strategy = strategies[rand() % 2];
    strategy->execute();
    return 0;
}