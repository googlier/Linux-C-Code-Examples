#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void add(int num) {
    Singleton* singleton = getInstance();
    singleton->data += num;
}

void subtract(int num) {
    Singleton* singleton = getInstance();
    singleton->data -= num;
}

Strategy strategies[] = { {add}, {subtract} };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createAddStrategy(int num) {
    return &strategies[0];
}

Strategy* createSubtractStrategy(int num) {
    return &strategies[1];
}

Factory factory = { {createAddStrategy}, {createSubtractStrategy} };

int main() {
    Strategy* strategy = factory.createAddStrategy(5);
    strategy->execute(3);

    strategy = factory.createSubtractStrategy(2);
    strategy->execute(1);

    Singleton* singleton = getInstance();
    printf("Result: %d\n", singleton->data);

    return 0;
}