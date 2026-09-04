#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void set_strategy(Strategy *strategy, int (*operation)(int, int)) {
    strategy->operation = operation;
}

int execute_strategy(Strategy *strategy, int a, int b) {
    return strategy->operation(a, b);
}

int main() {
    srand(time(0));

    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategy;
    set_strategy(&strategy, add);

    int result = 0;
    for (int i = 0; i < SIZE; i++) {
        result = execute_strategy(&strategy, result, arr[i]);
    }

    printf("Sum: %d\n", result);

    set_strategy(&strategy, subtract);
    int diff = arr[0];
    for (int i = 1; i < SIZE; i++) {
        diff = execute_strategy(&strategy, diff, arr[i]);
    }

    printf("Difference: %d\n", diff);

    return 0;
}