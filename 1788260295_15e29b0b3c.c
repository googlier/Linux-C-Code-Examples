#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_VALUE 100

typedef struct {
    int value;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.value = rand() % MAX_VALUE;
        instance.instanceCount++;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value * 3);
}

void strategy3(int value) {
    printf("Strategy 3: %d\n", value * 4);
}

void executeStrategy(Strategy* strategy, int value) {
    if (strategy != NULL) {
        strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int randomStrategy = rand() % 3;

    executeStrategy(&strategies[randomStrategy], singleton->value);

    return 0;
}