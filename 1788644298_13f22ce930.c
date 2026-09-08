#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x + x;
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int strategyCount = 2;

int main() {
    srand(time(NULL));
    int input = rand() % 100;
    int randomStrategy = rand() % strategyCount;

    printf("Input: %d\n", input);
    printf("Result: %d\n", strategies[randomStrategy].execute(input));

    return 0;
}