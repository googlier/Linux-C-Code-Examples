#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design pattern: Strategy

// Strategy interface
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

// Concrete strategy 1
int strategy1(int x) {
    return x * 2;
}

// Concrete strategy 2
int strategy2(int x) {
    return x + 5;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set strategy in context
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy in context
int execute_context(Context* context, int x) {
    return context->strategy->execute(x);
}

int main() {
    srand(time(0));
    Context context;
    Strategy* strategies[2] = { &strategy1, &strategy2 };
    set_strategy(&context, strategies[rand() % 2]);

    int x = rand() % 10;
    int result = execute_context(&context, x);

    printf("Input: %d, Result: %d\n", x, result);

    return 0;
}