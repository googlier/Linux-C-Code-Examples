#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[2] = {
    {strategyA},
    {strategyB}
};

int main() {
    srand(time(0));
    int choice = rand() % 2;

    strategies[choice].execute();

    return 0;
}