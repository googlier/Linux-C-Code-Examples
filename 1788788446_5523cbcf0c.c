#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);
void strategyA(int data) {
    printf("Strategy A: Data = %d\n", data);
}
void strategyB(int data) {
    printf("Strategy B: Data = %d\n", data);
}

void executeStrategy(Strategy strategy, int data) {
    strategy(data);
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton *singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Strategy Usage
    Strategy currentStrategy = strategyA;
    executeStrategy(currentStrategy, singletonInstance->data);

    // Change Strategy
    currentStrategy = strategyB;
    executeStrategy(currentStrategy, singletonInstance->data);

    return 0;
}