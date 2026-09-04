#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int number) {
    printf("Strategy A: %d * 2 = %d\n", number, number * 2);
}

void strategyB(int number) {
    printf("Strategy B: %d + 5 = %d\n", number, number + 5);
}

void strategyC(int number) {
    printf("Strategy C: %d / 3 = %d\n", number, number / 3);
}

int main() {
    srand(time(NULL));
    Strategy strategies[] = {strategyA, strategyB, strategyC};
    int randomStrategy = rand() % 3;
    int number = rand() % 100;

    strategies[randomStrategy].execute(number);

    return 0;
}