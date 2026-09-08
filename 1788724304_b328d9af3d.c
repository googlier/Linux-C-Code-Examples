#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(Singleton* instance) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: Data doubled = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data squared = %d\n", data * data);
}

// Factory Design Pattern
typedef Singleton* (*Factory)(Singleton*);

Singleton* createSingleton(Factory factory) {
    return factory(NULL);
}

int main() {
    srand(time(0));

    Factory factory = getInstance;
    Singleton* singleton = createSingleton(factory);
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);
    int selectedStrategy = rand() % numStrategies;

    strategies[selectedStrategy](singleton->data);

    return 0;
}