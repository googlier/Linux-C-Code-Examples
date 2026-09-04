#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance(Singleton** instance) {
    *instance = getInstance();
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

int main() {
    srand(time(0));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Factory Method
    Factory factory;
    factory.createInstance = createInstance;
    Singleton* singleton2;
    factory.createInstance(&singleton2);
    printf("Singleton Value from Factory: %d\n", singleton2->value);

    // Using Strategy Pattern
    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategy1;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategy2;
    }
    strategy->execute();
    free(strategy);

    return 0;
}