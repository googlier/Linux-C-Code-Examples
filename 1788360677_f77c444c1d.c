#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    if (choice == 1) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (choice == 2) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    Strategy* strategy = getStrategy(choice);
    if (strategy) {
        strategy->execute();
        free(strategy);
    }
    return 0;
}