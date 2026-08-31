#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

Strategy strategies[2] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int number = rand() % 100;
    strategies[choice](number);
    return 0;
}