#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }

    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void StrategyA() {
    printf("Executing Strategy A\n");
}

void StrategyB() {
    printf("Executing Strategy B\n");
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = SingletonGetInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&StrategyA : (Strategy*)&StrategyB;
    executeStrategy(strategy);

    return 0;
}