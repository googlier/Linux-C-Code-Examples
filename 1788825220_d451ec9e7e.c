#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        return instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value * 3);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Create Singleton Instance
    Singleton* singleton = getInstance(rand() % 100);
    if (singleton) {
        printf("Singleton Instance Value: %d\n", singleton->value);
    } else {
        printf("Singleton Instance Creation Failed\n");
    }

    // Choose Random Strategy
    Strategy strategies[2] = {strategyA, strategyB};
    Strategy* chosenStrategy = &strategies[rand() % 2];

    // Execute Chosen Strategy
    executeStrategy(chosenStrategy, singleton->value);

    free(singleton);

    return 0;
}