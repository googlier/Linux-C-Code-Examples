#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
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

// Factory method pattern implementation
typedef struct Factory {
    Singleton* (*createInstance)(int);
} Factory;

Factory factory = {getInstance};

// Strategy pattern implementation
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategy1(int data) {
    return data * 2;
}

int strategy2(int data) {
    return data + 10;
}

Strategy strategies[] = {strategy1, strategy2};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = factory.createInstance(data);
    int strategyIndex = rand() % strategyCount;
    int result = strategies[strategyIndex](singleton->data);
    printf("Data: %d, Strategy: %d, Result: %d\n", singleton->data, strategyIndex, result);
    free(singleton);
    return 0;
}