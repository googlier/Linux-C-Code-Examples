#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b == 0) {
        return 0;
    }
    return a / b;
}

void set_strategy(Strategy* s, int (*func)(int, int)) {
    s->execute = func;
}

int main() {
    srand(time(NULL));

    int a = rand() % 100;
    int b = rand() % 100;

    Strategy strategy;
    int operation = rand() % 4;

    switch (operation) {
        case 0:
            set_strategy(&strategy, add);
            break;
        case 1:
            set_strategy(&strategy, subtract);
            break;
        case 2:
            set_strategy(&strategy, multiply);
            break;
        case 3:
            set_strategy(&strategy, divide);
            break;
    }

    int result = strategy.execute(a, b);
    printf("Result of operation between %d and %d: %d\n", a, b, result);

    return 0;
}