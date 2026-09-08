#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Executing strategy 1 with value: %d\n", value);
}

void strategy2(int value) {
    printf("Executing strategy 2 with value: %d\n", value);
}

Strategy strategies[] = {strategy1, strategy2};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    int strategyIndex = rand() % strategyCount;
    strategies[strategyIndex](value);
    free(singleton);
    return 0;
}