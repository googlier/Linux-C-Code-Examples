#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1
void strategy1(int data) {
    printf("Executing strategy 1: %d\n", data * 2);
}

// Concrete strategy 2
void strategy2(int data) {
    printf("Executing strategy 2: %d\n", data * 3);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set strategy
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy
void execute_strategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy* strategies[2] = {strategy1, strategy2};

    // Randomly choose a strategy
    int random_strategy = rand() % 2;
    set_strategy(&context, strategies[random_strategy]);

    // Execute chosen strategy
    execute_strategy(&context, 5);

    return 0;
}