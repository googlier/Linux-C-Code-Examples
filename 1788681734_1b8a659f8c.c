#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void setStrategy(int index) {
    strategyIndex = index;
}

void executeStrategy(int data) {
    strategies[strategyIndex](data);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton *singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    // Set random strategy
    int randomStrategy = rand() % 2;
    setStrategy(randomStrategy);

    // Execute strategy
    executeStrategy(singleton->data);

    return 0;
}