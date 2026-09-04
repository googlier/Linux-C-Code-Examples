#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void strategyC() {
    printf("Executing Strategy C\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    Strategy* strategy;

    switch (choice) {
        case 0:
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = strategyA;
            break;
        case 1:
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = strategyB;
            break;
        case 2:
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = strategyC;
            break;
    }

    if (strategy != NULL) {
        strategy->execute();
        free(strategy);
    }

    return 0;
}