#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void operationA(int data) {
    printf("Operation A: %d\n", data);
}

void operationB(int data) {
    printf("Operation B: %d\n", data);
}

Strategy strategies[] = { { operationA }, { operationB } };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    return &strategies[0];
}

Strategy* createStrategyB(int data) {
    return &strategies[1];
}

Factory factories[] = { { createStrategyA }, { createStrategyB } };

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int choice = rand() % 2;
    Strategy* strategy = factories[choice](singleton->data);
    strategy->operation(singleton->data);

    return 0;
}