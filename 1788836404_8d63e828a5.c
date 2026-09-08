#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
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

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data = %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2: Data = %d\n", data);
}

Strategy strategies[] = { {strategy1}, {strategy2} };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factory = {strategies[rand() % 2].execute};

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    int data = singleton->data;
    factory.createStrategy(data);
    return 0;
}