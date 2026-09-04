#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = 0;
            instance->count = 0;
        }
        instanceCount++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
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
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;
    singleton->count++;

    printf("Singleton value: %d, Count: %d\n", singleton->value, singleton->count);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;

    if (choice == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    executeStrategy(strategy, singleton->value);

    free(strategy);

    return 0;
}