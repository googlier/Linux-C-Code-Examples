#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { { strategyA }, { strategyB } };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(0));
    int randomIndex = rand() % strategyCount;

    Strategy* selectedStrategy = &strategies[randomIndex];
    selectedStrategy->execute();

    return 0;
}