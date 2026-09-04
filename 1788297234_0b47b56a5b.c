#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int currentStrategy = 0;

void setStrategy(int strategy) {
    if (strategy >= 0 && strategy < sizeof(strategies)/sizeof(strategies[0])) {
        currentStrategy = strategy;
    }
}

void executeStrategy(void) {
    strategies[currentStrategy].execute();
}

int main() {
    srand(time(NULL));
    int randomStrategy = rand() % 2;

    setStrategy(randomStrategy);
    executeStrategy();

    return 0;
}