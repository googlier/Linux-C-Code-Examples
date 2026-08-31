```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Design pattern: Strategy

// Strategy interface
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

// Concrete strategy: Addition
int add(int a, int b) {
    return a + b;
}

// Concrete strategy: Subtraction
int subtract(int a, int b) {
    return a - b;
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
int execute_strategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[] = { {add}, {subtract} };
    int num_strategies = sizeof(strategies) / sizeof(strategies[0]);

    int a = rand() % MAX_SIZE;
    int b = rand() % MAX_SIZE;
    int choice = rand() % num_strategies;

    set_strategy(&context, &strategies[choice]);
    int result = execute_strategy(&context, a, b);

    printf("Result: %d\n", result);

    return 0;
}
```