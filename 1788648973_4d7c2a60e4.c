#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x + 10);
}

void strategyC(int x) {
    printf("Executing Strategy C: %d\n", x - 5);
}

void context(Strategy *strategy, int x) {
    strategy->execute(x);
}

int main() {
    srand(time(0));
    int x = rand() % 100;
    int strategyType = rand() % 3;

    Strategy strategies[3];
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;
    strategies[2].execute = strategyC;

    context(&strategies[strategyType], x);

    return 0;
}