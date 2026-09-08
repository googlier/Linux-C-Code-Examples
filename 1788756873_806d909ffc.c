#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value doubled = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value incremented by 5 = %d\n", value + 5);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {strategyA}, {strategyB} };
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int value = singleton->value;
    int randomStrategy = rand() % numStrategies;

    executeStrategy(&strategies[randomStrategy], value);

    return 0;
}