#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy Pattern Interface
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

// Set Strategy in Context
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
int execute_strategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(0));

    Context context;
    Strategy strategies[] = {{add}, {subtract}};
    int strategy_index = rand() % 2;

    set_strategy(&context, &strategies[strategy_index]);

    int a = rand() % MAX;
    int b = rand() % MAX;

    int result = execute_strategy(&context, a, b);

    printf("Operation: %d %c %d = %d\n", a, strategy_index == 0 ? '+' : '-', b, result);

    return 0;
}