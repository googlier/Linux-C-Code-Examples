#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d * 2 = %d\n", x, x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d * 3 = %d\n", x, x * 3);
}

void strategyC(int x) {
    printf("Strategy C: %d * 4 = %d\n", x, x * 4);
}

Strategy strategies[] = {strategyA, strategyB, strategyC};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int x = rand() % 100;
    int chosen_strategy = rand() % strategy_count;

    strategies[chosen_strategy](x);

    return 0;
}