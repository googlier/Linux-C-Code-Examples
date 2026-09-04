#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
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

void executeAdd(int num) {
    printf("Added: %d\n", num);
}

void executeSubtract(int num) {
    printf("Subtracted: %d\n", num);
}

Strategy strategies[2] = { {executeAdd}, {executeSubtract} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyAdd(int num) {
    return &strategies[0];
}

Strategy* createStrategySubtract(int num) {
    return &strategies[1];
}

Factory factory = { {createStrategyAdd}, {createStrategySubtract} };

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    int num = rand() % 2;
    Strategy* strategy = factory.createStrategy[num](num);
    strategy->execute(num);

    return 0;
}