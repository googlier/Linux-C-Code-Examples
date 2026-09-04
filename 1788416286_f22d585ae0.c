#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x * 3);
}

void context(Strategy *strategy, int x) {
    strategy->execute(x);
}

int main() {
    srand(time(0));
    Strategy strategies[] = {{strategyA}, {strategyB}};
    int randomStrategy = rand() % 2;
    int input = 10;

    context(&strategies[randomStrategy], input);

    return 0;
}