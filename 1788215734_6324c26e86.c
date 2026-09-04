#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instances[MAX_INSTANCES] = {{0}};
    if (instances[0].instance_count == 0) {
        instances[0].instance_count = 1;
    }
    return instances;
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

void executeStrategy(int choice) {
    strategies[choice % 2].execute();
}

int main() {
    srand(time(NULL));
    Singleton* instance = getSingletonInstance();
    instance->value = rand() % 100;

    printf("Singleton value: %d\n", instance->value);

    executeStrategy(rand() % 2);

    return 0;
}