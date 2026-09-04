#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    int randomStrategy = rand() % 2;
    int value = rand() % 100;

    strategies[randomStrategy].execute(value);

    return 0;
}