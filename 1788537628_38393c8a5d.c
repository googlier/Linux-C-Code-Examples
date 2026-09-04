#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy1() {
    Singleton* instance = factory.createInstance();
    instance->value = 10;
    printf("Strategy 1: Value = %d\n", instance->value);
}

void strategy2() {
    Singleton* instance = factory.createInstance();
    instance->value = 20;
    printf("Strategy 2: Value = %d\n", instance->value);
}

Strategy strategies[] = {strategy1, strategy2};
int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int randomStrategy = rand() % numStrategies;
    strategies[randomStrategy]();
    return 0;
}