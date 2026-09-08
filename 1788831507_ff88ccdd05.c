#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

// Concrete strategy for addition
typedef struct AddStrategy {
    Strategy base;
    int value;
} AddStrategy;

// Concrete strategy for subtraction
typedef struct SubtractStrategy {
    Strategy base;
    int value;
} SubtractStrategy;

// Function to create an addition strategy
Strategy* create_add_strategy(int value) {
    AddStrategy* strategy = malloc(sizeof(AddStrategy));
    strategy->base.execute = (int (*)(int)) &add;
    strategy->value = value;
    return (Strategy*) strategy;
}

// Function to create a subtraction strategy
Strategy* create_subtract_strategy(int value) {
    SubtractStrategy* strategy = malloc(sizeof(SubtractStrategy));
    strategy->base.execute = (int (*)(int)) &subtract;
    strategy->value = value;
    return (Strategy*) strategy;
}

// Function to add a value
int add(int x, int value) {
    return x + value;
}

// Function to subtract a value
int subtract(int x, int value) {
    return x - value;
}

// Context using strategy
typedef struct Context {
    Strategy* strategy;
} Context;

// Function to set strategy
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Function to execute strategy
int execute_strategy(Context* context, int x) {
    return context->strategy->execute(x, context->strategy->value);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy* strategy;

    int choice = rand() % 2;
    int value = rand() % 100;

    if (choice == 0) {
        strategy = create_add_strategy(value);
    } else {
        strategy = create_subtract_strategy(value);
    }

    set_strategy(&context, strategy);
    int result = execute_strategy(&context, 100);

    printf("Result: %d\n", result);

    free(strategy);

    return 0;
}