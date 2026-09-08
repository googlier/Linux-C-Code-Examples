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

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singletonInstance = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy Usage
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], singletonInstance->data);

    return 0;
}