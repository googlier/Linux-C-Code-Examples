#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    Singleton* (*createSingleton)();
} Factory;

Factory factory = {getInstance};

// Strategy Pattern
typedef void (*Strategy)();
void strategyA() {
    Singleton* instance = factory.createSingleton();
    instance->value = 10;
    printf("Value: %d\n", instance->value);
}
void strategyB() {
    Singleton* instance = factory.createSingleton();
    instance->value = 20;
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    Strategy strategies[] = {strategyA, strategyB};
    int index = rand() % 2;
    strategies[index]();
    return 0;
}