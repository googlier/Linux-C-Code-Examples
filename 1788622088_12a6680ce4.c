#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategies[] = { {strategyA}, {strategyB} };

    strategies[choice].execute(5);

    return 0;
}