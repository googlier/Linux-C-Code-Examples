#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCE && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance_count++;
    }

    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

void strategyC(int value) {
    printf("Executing Strategy C: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(0));
    int random_value = rand() % 100;

    Singleton* singleton = getInstance(random_value);
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };
    int random_strategy = rand() % 3;

    executeStrategy(&strategies[random_strategy], random_value);

    return 0;
}