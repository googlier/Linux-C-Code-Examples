#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int x) {
    printf("Added: %d\n", x);
}

void subtract(int x) {
    printf("Subtracted: %d\n", x);
}

Strategy strategies[] = {
    {add},
    {subtract}
};

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createAddStrategy(int x) {
    return &strategies[0];
}

Strategy* createSubtractStrategy(int x) {
    return &strategies[1];
}

StrategyFactory factory = {
    createAddStrategy,
    createSubtractStrategy
};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int operation = rand() % 2;
    Strategy* strategy = factory.createStrategy(operation);
    strategy->execute(singleton->value);

    return 0;
}