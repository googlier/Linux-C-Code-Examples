#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    printf("Creating Singleton instance\n");
    getInstance();
}

Factory factories[] = { { createSingleton } };

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { { strategyA }, { strategyB } };

int main() {
    srand(time(0));

    int choice1 = rand() % 2;
    int choice2 = rand() % 2;

    factories[choice1].create();
    strategies[choice2].execute();

    return 0;
}