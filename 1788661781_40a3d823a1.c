#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int value) {
    Singleton* instance = getInstance();
    instance->data += value;
}

void executeSubtract(int value) {
    Singleton* instance = getInstance();
    instance->data -= value;
}

Strategy strategies[] = { {executeAdd}, {executeSubtract} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createAddStrategy(int value) {
    return (Strategy*)&strategies[0];
}

Strategy* createSubtractStrategy(int value) {
    return (Strategy*)&strategies[1];
}

Factory factory = { {createAddStrategy}, {createSubtractStrategy} };

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Strategy* strategy = choice == 0 ? factory.createStrategy(5) : factory.createStrategy(-5);
    strategy->execute(10);
    Singleton* instance = getInstance();
    printf("Result: %d\n", instance->data);
    return 0;
}