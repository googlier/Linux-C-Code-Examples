#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data * 2 = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data + 5 = %d\n", data + 5);
}

Strategy strategies[2] = { {strategyA}, {strategyB} };

// State Pattern
typedef struct {
    void (*handle)(int);
} State;

void stateA(int data) {
    printf("State A: Processing data\n");
}

void stateB(int data) {
    printf("State B: Processing data\n");
}

State states[2] = { {stateA}, {stateB} };

// Factory Method Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory factories[2] = { {getInstance}, {getInstance} };

int main() {
    srand(time(NULL));

    int choice = rand() % 2;

    // Singleton
    Singleton* instance = factories[choice]();
    printf("Singleton Data: %d\n", instance->data);

    // Strategy
    strategies[choice].execute(instance->data);

    // State
    states[choice].handle(instance->data);

    return 0;
}