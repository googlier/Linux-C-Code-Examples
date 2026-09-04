#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count].data = rand();
        count++;
    }

    return &instance[0];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void strategyC() {
    printf("Executing Strategy C\n");
}

void executeStrategy(Strategy* strategy) {
    if (strategy != NULL) {
        strategy->execute();
    }
}

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };
    int randomStrategy = rand() % 3;
    executeStrategy(&strategies[randomStrategy]);

    return 0;
}