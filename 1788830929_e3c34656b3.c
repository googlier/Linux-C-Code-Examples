#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE + 1;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value * 2 = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value + 10 = %d\n", value + 10);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {strategyA}, {strategyB} };
    int randomStrategy = rand() % 2;

    executeStrategy(&strategies[randomStrategy], singleton->value);

    return 0;
}