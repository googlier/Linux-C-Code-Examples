#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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
    if (b == 0) {
        return 0;
    }
    return a / b;
}

// Context
typedef struct Context {
    Strategy *strategy;
    int (*execute)(int, int);
} Context;

void set_strategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
    context->execute = strategy->execute;
}

int execute(Context *context, int a, int b) {
    return context->execute(a, b);
}

int main() {
    srand(time(0));

    Strategy strategies[4] = { { add }, { subtract }, { multiply }, { divide } };

    int a = rand() % 100;
    int b = rand() % 100;

    Context context;
    set_strategy(&context, &strategies[rand() % 4]);

    int result = execute(&context, a, b);

    printf("Result: %d\n", result);

    return 0;
}