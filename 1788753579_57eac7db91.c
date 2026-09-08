#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int value) {
    return &strategies[0];
}

Strategy* createStrategyB(int value) {
    return &strategies[1];
}

Factory factory = { .createStrategy = createStrategyA };

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    Strategy* strategy = factory.createStrategy(singleton->value);
    strategy->execute(singleton->value);
    return 0;
}