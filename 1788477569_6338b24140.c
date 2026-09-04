#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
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
    if (b != 0) return a / b;
    return 0;
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void set_strategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

int execute_strategy(Context *context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));

    int a = rand() % 100;
    int b = rand() % 100;

    Strategy strategies[] = { {add}, {subtract}, {multiply}, {divide} };
    Context context;

    int choice = rand() % 4;

    set_strategy(&context, &strategies[choice]);

    int result = execute_strategy(&context, a, b);

    printf("a = %d, b = %d, result = %d\n", a, b, result);

    return 0;
}