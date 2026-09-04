#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

void contextExecute(Strategy* strategy) {
    if (strategy) {
        strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    contextExecute(&strategies[choice]);
    return 0;
}