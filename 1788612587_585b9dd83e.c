#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

// Concrete Strategy 1: Addition
int add(int a, int b) {
    return a + b;
}

// Concrete Strategy 2: Subtraction
int subtract(int a, int b) {
    return a - b;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set Strategy
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
int executeStrategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    Context context;

    // Randomly choose a strategy
    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&add : (Strategy*)&subtract;

    setStrategy(&context, strategy);

    int a = rand() % 100;
    int b = rand() % 100;

    int result = executeStrategy(&context, a, b);

    printf("Result: %d\n", result);

    return 0;
}