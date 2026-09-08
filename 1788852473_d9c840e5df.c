#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

void context(int x) {
    srand(time(NULL));
    int randomStrategy = rand() % strategyCount;
    strategies[randomStrategy](x);
}

int main() {
    context(42);
    return 0;
}