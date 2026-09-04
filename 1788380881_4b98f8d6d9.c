#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Strategy
typedef struct Strategy {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void executeStrategy(Strategy* strategy, int a, int b) {
    int result = strategy->operation(a, b);
    printf("Result: %d\n", result);
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;

    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.operation = add;
    } else {
        strategy.operation = subtract;
    }

    executeStrategy(&strategy, a, b);

    return 0;
}