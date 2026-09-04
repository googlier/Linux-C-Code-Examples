#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Result: %d\n", a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Result: %.2f\n", (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

// Context
typedef struct Context {
    Strategy* strategy;
    int a;
    int b;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->a, context->b);
}

int main() {
    srand(time(NULL));

    Context context;
    context.a = rand() % 100;
    context.b = rand() % 100;

    Strategy* strategies[4] = {NULL, NULL, NULL, NULL};
    strategies[0] = (Strategy){add};
    strategies[1] = (Strategy){subtract};
    strategies[2] = (Strategy){multiply};
    strategies[3] = (Strategy){divide};

    int choice = rand() % 4;

    setStrategy(&context, strategies[choice]);
    executeStrategy(&context);

    return 0;
}