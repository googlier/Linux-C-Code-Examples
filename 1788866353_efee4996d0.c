#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Random value between 0 and 99
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

void executeStrategy(Strategy* strategy, int x) {
    strategy->execute(x);
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {strategyA}, {strategyB} };
    executeStrategy(&strategies[rand() % 2], singleton->value); // Randomly choose strategy and execute

    return 0;
}