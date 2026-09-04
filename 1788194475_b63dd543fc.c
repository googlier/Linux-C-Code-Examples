#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * 2;
}

int strategyB(int x) {
    return x + 5;
}

// Context
typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->data = context->strategy->execute(context->data);
}

// Main function
int main() {
    srand(time(NULL));

    int choice = rand() % 2;

    Context context;
    context.data = 10;

    Strategy strategies[2] = { {strategyA}, {strategyB} };

    setStrategy(&context, &strategies[choice]);

    executeStrategy(&context);

    printf("Result: %d\n", context.data);

    return 0;
}