#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Strategy Interface
typedef struct {
    void (*execute)(int, int);
} Strategy;

// Concrete Strategy: Addition
void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

// Concrete Strategy: Subtraction
void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

// Set Strategy
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
void executeStrategy(Context* context, int a, int b) {
    context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy* strategies[2] = {add, subtract};
    int randomIndex = rand() % 2;

    setStrategy(&context, strategies[randomIndex]);
    executeStrategy(&context, 10, 5);

    return 0;
}