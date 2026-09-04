#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy *(*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    Strategy *s = (Strategy*)malloc(sizeof(Strategy));
    s->execute = strategyA;
    s->execute(data);
    return s;
}

Strategy* createStrategyB(int data) {
    Strategy *s = (Strategy*)malloc(sizeof(Strategy));
    s->execute = strategyB;
    s->execute(data);
    return s;
}

Factory factory = {createStrategyA, createStrategyB};

int main() {
    srand(time(NULL));
    int data = rand() % MAX;
    Singleton *singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    int strategy = rand() % 2;
    if (strategy == 0) {
        Strategy *s = factory.createStrategyA(data);
    } else {
        Strategy *s = factory.createStrategyB(data);
    }

    return 0;
}