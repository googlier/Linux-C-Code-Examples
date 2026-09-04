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
        instance->value = 42; // Just a random value
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* data) {
    *data += 1;
}

void strategyB(int* data) {
    *data *= 2;
}

Strategy strategies[] = { {strategyA}, {strategyB} };
#define STRATEGY_COUNT (sizeof(strategies) / sizeof(strategies[0]))

int main() {
    srand(time(NULL));
    int data = 0;

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int strategyIndex = rand() % STRATEGY_COUNT;
    strategies[strategyIndex].execute(&data);
    printf("Data after strategy execution: %d\n", data);

    return 0;
}