#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void context(Strategy *strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    Strategy *strategy;
    int choice = rand() % 2;

    if (choice == 0) {
        strategy = (Strategy *)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy *)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    context(strategy);

    free(strategy);

    printf("Singleton instance: %d\n", getInstance());

    return 0;
}