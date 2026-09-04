#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Interface for Strategy
typedef struct {
    int (*execute)(int, int);
} Strategy;

// Concrete Strategy: Addition
int addition(int a, int b) {
    return a + b;
}

// Concrete Strategy: Subtraction
int subtraction(int a, int b) {
    return a - b;
}

// Context that uses a strategy
typedef struct {
    Strategy* strategy;
} Context;

// Set strategy in context
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy
int execute_strategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    Strategy addition_strategy = {addition};
    Strategy subtraction_strategy = {subtraction};

    Context context;

    if (choice == 0) {
        set_strategy(&context, &addition_strategy);
    } else {
        set_strategy(&context, &subtraction_strategy);
    }

    int result = execute_strategy(&context, a, b);

    printf("Result of %d %s %d = %d\n", a, choice ? "-" : "+", b, result);

    return 0;
}