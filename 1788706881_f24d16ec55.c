#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Executing strategy B: %d\n", value * 3);
}

Strategy strategies[] = {strategyA, strategyB};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int value = rand() % 10 + 1;
    Strategy* current_strategy = &strategies[rand() % strategy_count];

    current_strategy->execute(value);

    return 0;
}