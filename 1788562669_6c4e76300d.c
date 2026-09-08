#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int param) {
    printf("Creating Strategy A with param: %d\n", param);
    return &strategies[0];
}

Strategy* createStrategyB(int param) {
    printf("Creating Strategy B with param: %d\n", param);
    return &strategies[1];
}

Factory factory = { .createStrategy = (Strategy* (*)(int))createStrategyA };

// Main function
int main(void) {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    int choice = rand() % 2; // Randomly choose between Strategy A and B
    Strategy* strategy = factory.createStrategy(choice);

    if (strategy != NULL) {
        strategy->execute();
    }

    return 0;
}