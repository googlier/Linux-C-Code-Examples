#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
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

Strategy strategies[] = {strategyA, strategyB};

void executeStrategy(int choice) {
    strategies[choice%2]();
}

int main() {
    srand(time(0));

    // Singleton Example
    Singleton *singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Example
    int choice = rand() % 2;
    executeStrategy(choice);

    return 0;
}