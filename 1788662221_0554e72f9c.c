#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 3);
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factory = {
    .createStrategy = strategyA
};

Strategy* createStrategy(int type) {
    if (type == 1) {
        factory.createStrategy = strategyA;
    } else {
        factory.createStrategy = strategyB;
    }
    return factory.createStrategy;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int type = rand() % 2 + 1;
    Strategy* strategy = createStrategy(type);
    strategy(singleton->value);

    return 0;
}