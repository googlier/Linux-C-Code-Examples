#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design pattern: Strategy
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void context(Strategy *strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Strategy strategies[] = {
        {strategyA},
        {strategyB}
    };

    context(&strategies[choice]);
    return 0;
}