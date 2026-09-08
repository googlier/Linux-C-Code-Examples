#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB};
int currentStrategy = 0;

void setStrategy(int strategy) {
    currentStrategy = strategy % 2;
}

void executeStrategy(int data) {
    strategies[currentStrategy](data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    setData(rand() % 100);
    printf("Singleton Data: %d\n", getData());

    // Strategy Pattern Usage
    setStrategy(rand() % 2);
    executeStrategy(rand() % 100);

    return 0;
}