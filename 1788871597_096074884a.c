#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random initialization
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

typedef struct {
    Singleton* (*createSingleton)();
} ConcreteCreator;

void createSingleton() {
    printf("Singleton created with value: %d\n", getInstance()->value);
}

ConcreteCreator creator = { createSingleton };

int main() {
    srand(time(NULL));
    Creator* creatorPtr = (Creator*)&creator;
    creatorPtr->create();
    return 0;
}