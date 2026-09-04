#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy getStrategy(int choice) {
    Strategy s;
    if (choice == 1) {
        s.execute = strategyA;
    } else {
        s.execute = strategyB;
    }
    return s;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    Strategy strategy = getStrategy(choice);
    strategy.execute();
    return 0;
}