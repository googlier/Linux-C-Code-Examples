#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { { strategyA }, { strategyB } };

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;

    strategies[choice].execute();

    return 0;
}