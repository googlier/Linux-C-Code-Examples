#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data);
}

Strategy strategies[] = { {strategy1}, {strategy2} };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factory = { .createStrategy = NULL };

void initializeFactory() {
    factory.createStrategy = (Strategy* (*)(int))strategies[rand() % 2].execute;
}

int main() {
    srand(time(NULL));
    initializeFactory();

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    factory.createStrategy(singleton->data);

    free(singleton);
    return 0;
}