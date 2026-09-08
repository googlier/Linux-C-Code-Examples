#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value / 2);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {strategy1}, {strategy2} };
    int strategyIndex = rand() % 2;
    executeStrategy(&strategies[strategyIndex], singleton->value);

    return 0;
}