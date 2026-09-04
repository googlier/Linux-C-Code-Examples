#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct {
    void (*execute)(int, int);
} Strategy;

// Concrete strategies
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
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int a, int b) {
    if (context->strategy != NULL) {
        context->strategy->execute(a, b);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategies[] = {add, subtract, multiply, divide};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int a = rand() % 100;
    int b = rand() % 100;

    int strategyIndex = rand() % numStrategies;
    setStrategy(&context, strategies + strategyIndex);

    executeStrategy(&context, a, b);

    return 0;
}