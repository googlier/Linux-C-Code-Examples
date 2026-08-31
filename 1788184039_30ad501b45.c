#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * value * value);
}

void strategyC(int value) {
    printf("Strategy C: %d\n", value + value);
}

Strategy getStrategy(int choice) {
    Strategy strategy;
    switch (choice % 3) {
        case 0:
            strategy.execute = strategyA;
            break;
        case 1:
            strategy.execute = strategyB;
            break;
        case 2:
            strategy.execute = strategyC;
            break;
    }
    return strategy;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    int strategyChoice = rand() % 10;
    Strategy myStrategy = getStrategy(strategyChoice);
    myStrategy.execute(value);
    return 0;
}