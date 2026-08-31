#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1
void strategy1(int data) {
    printf("Strategy 1: %d\n", data);
}

// Concrete strategy 2
void strategy2(int data) {
    printf("Strategy 2: %d\n", data * data);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

// Set strategy
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy
void execute_strategy(Context* context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy* strategies[2] = {strategy1, strategy2};
    int random_strategy = rand() % 2;

    set_strategy(&context, strategies[random_strategy]);
    execute_strategy(&context, 5);

    return 0;
}