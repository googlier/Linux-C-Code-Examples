#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategy1(int *value) {
    *value += 10;
}

void strategy2(int *value) {
    *value *= 2;
}

Strategy strategies[] = { { strategy1 }, { strategy2 } };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategy1(int value) {
    return &strategies[0];
}

Strategy* createStrategy2(int value) {
    return &strategies[1];
}

Factory factory = { { createStrategy1, createStrategy2 } };

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int value = singleton->value;
    Factory factoryInstance = factory;
    Strategy *strategy = factoryInstance.createStrategy(rand() % 2);
    strategy->execute(&value);
    printf("Modified Value: %d\n", value);

    return 0;
}