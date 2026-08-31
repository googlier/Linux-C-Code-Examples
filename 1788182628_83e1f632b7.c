#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Interface
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

// Concrete Strategy: Addition
int add(int a, int b) {
    return a + b;
}

// Concrete Strategy: Subtraction
int subtract(int a, int b) {
    return a - b;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set Strategy
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
int execute_strategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int operation = rand() % 2;

    Context context;
    Strategy* strategy = (operation == 0) ? (Strategy*)&add : (Strategy*)&subtract;

    set_strategy(&context, strategy);

    int result = execute_strategy(&context, a, b);

    printf("Random number 1: %d\n", a);
    printf("Random number 2: %d\n", b);
    printf("Operation: %s\n", (operation == 0) ? "Add" : "Subtract");
    printf("Result: %d\n", result);

    return 0;
}