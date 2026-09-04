#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Executing Strategy 1 with data: %d\n", data);
}

void strategy2(int data) {
    printf("Executing Strategy 2 with data: %d\n", data);
}

Strategy strategies[] = { { strategy1 }, { strategy2 } };

// Factory Method Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategy1(int data) {
    return &strategies[0];
}

Strategy* createStrategy2(int data) {
    return &strategies[1];
}

Factory factory = { createStrategy1 };

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Strategy* strategy = factory.createStrategy(data);
    strategy->execute(data);
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}