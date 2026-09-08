#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Strategy interface
typedef struct strategy {
    int (*execute)(int, int);
} strategy_t;

// Concrete strategy: Addition
int addition_strategy(int a, int b) {
    return a + b;
}

// Concrete strategy: Subtraction
int subtraction_strategy(int a, int b) {
    return a - b;
}

// Context
typedef struct context {
    strategy_t *strategy;
} context_t;

void set_strategy(context_t *context, strategy_t *strategy) {
    context->strategy = strategy;
}

int execute_strategy(context_t *context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    int a = rand() % MAX_NUM;
    int b = rand() % MAX_NUM;
    int choice = rand() % 2;

    context_t context;
    strategy_t strategies[2] = { {addition_strategy}, {subtraction_strategy} };

    set_strategy(&context, &strategies[choice]);

    int result = execute_strategy(&context, a, b);
    printf("Result: %d\n", result);

    return 0;
}