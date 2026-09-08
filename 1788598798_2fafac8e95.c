#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Executing Strategy 1 with value: %d\n", value);
}

void strategy2(int value) {
    printf("Executing Strategy 2 with value: %d\n", value);
}

void executeStrategy(Strategy *strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    // Singleton
    Singleton *singleton = getInstance(value);
    printf("Singleton data: %d\n", singleton->data);

    // Strategy
    Strategy strategies[2] = {{strategy1}, {strategy2}};
    int strategyIndex = rand() % 2;
    executeStrategy(&strategies[strategyIndex], value);

    return 0;
}