#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy: Add
typedef struct {
    Strategy strategy;
} AddStrategy;

void add_execute(int x) {
    printf("Adding: %d\n", x);
}

// Concrete strategy: Subtract
typedef struct {
    Strategy strategy;
} SubtractStrategy;

void subtract_execute(int x) {
    printf("Subtracting: %d\n", x);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void execute_strategy(Context* context, int x) {
    context->strategy->execute(x);
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Context context;
    Strategy* strategy;

    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(AddStrategy));
        strategy->execute = add_execute;
    } else {
        strategy = (Strategy*)malloc(sizeof(SubtractStrategy));
        strategy->execute = subtract_execute;
    }

    set_strategy(&context, strategy);

    execute_strategy(&context, 5);

    free(strategy);

    return 0;
}