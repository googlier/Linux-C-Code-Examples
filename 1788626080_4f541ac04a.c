#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d * 3 = %d\n", num, num * 3);
}

void strategyC(int num) {
    printf("Strategy C: %d * 4 = %d\n", num, num * 4);
}

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;
    int strategy = rand() % 3;

    Strategy strategies[3] = { {strategyA}, {strategyB}, {strategyC} };

    strategies[strategy].execute(num);

    return 0;
}