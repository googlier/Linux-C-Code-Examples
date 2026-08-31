```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    int (*execute)(int);
} Strategy;

int multiplyByTwo(int x) {
    return x * 2;
}

int addFive(int x) {
    return x + 5;
}

void setStrategy(Strategy* strategy, int (*func)(int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL));
    int input = rand() % 100;
    Strategy strategy;

    // Randomly select a strategy
    if (rand() % 2 == 0) {
        setStrategy(&strategy, multiplyByTwo);
    } else {
        setStrategy(&strategy, addFive);
    }

    int result = strategy.execute(input);
    printf("Input: %d, Result: %d\n", input, result);

    return 0;
}
```