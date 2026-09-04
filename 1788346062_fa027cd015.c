#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Strategy interface
typedef struct {
    void (*execute)(int, int);
} Strategy;

// Concrete Strategy 1: Addition
void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

// Concrete Strategy 2: Subtraction
void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

// Context
typedef struct {
    Strategy *strategy;
} Context;

// Set strategy
void set_strategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy
void execute_strategy(Context *context, int a, int b) {
    context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    Context context;
    if (choice == 0) {
        Strategy add_strategy = {add};
        set_strategy(&context, &add_strategy);
    } else {
        Strategy sub_strategy = {subtract};
        set_strategy(&context, &sub_strategy);
    }

    execute_strategy(&context, a, b);

    return 0;
}