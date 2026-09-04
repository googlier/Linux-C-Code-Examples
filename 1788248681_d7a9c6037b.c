#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.data = value;
    return &instance;
}

// Strategy Pattern

typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B: %d\n", value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Method Pattern

typedef struct {
    int (*createInstance)(int);
} Factory;

int createInstanceA(int value) {
    return getInstance(value)->data;
}

int createInstanceB(int value) {
    return getInstance(value)->data * 2;
}

Factory factories[] = { {createInstanceA}, {createInstanceB} };

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    int strategyIndex = rand() % 2;
    int factoryIndex = rand() % 2;

    Strategy* strategy = &strategies[strategyIndex];
    Factory* factory = &factories[factoryIndex];

    printf("Random value: %d\n", value);
    printf("Selected strategy: Strategy %d\n", strategyIndex + 1);
    printf("Selected factory: Factory %d\n", factoryIndex + 1);

    strategy->execute(value);
    printf("Factory result: %d\n", factory->createInstance(value));

    return 0;
}