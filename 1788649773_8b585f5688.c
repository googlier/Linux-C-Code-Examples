#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES] = {{0}};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].value = value;
        count++;
    }

    return &instances[0];
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    int value = rand() % 100;

    Singleton* instance = getInstance(value);
    printf("Singleton Value: %d\n", instance->value);

    Strategy strategies[] = {{strategyA}, {strategyB}};
    int strategyIndex = rand() % 2;

    executeStrategy(&strategies[strategyIndex], value);

    return 0;
}