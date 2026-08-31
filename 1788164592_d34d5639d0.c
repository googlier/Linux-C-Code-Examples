#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*create)(int);
} Factory;

int createObject(int value) {
    return value;
}

Factory factory = {
    .create = createObject
};

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B: %d\n", value);
}

Strategy strategies[] = {
    { .execute = strategyA },
    { .execute = strategyB }
};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = randomValue;
    printf("Singleton Value: %d\n", singletonInstance->value);

    int choice = rand() % 2;
    strategies[choice].execute(singletonInstance->value);

    int factoryValue = factory.create(randomValue);
    printf("Factory Value: %d\n", factoryValue);

    return 0;
}