#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int add(int a) {
    return a + 10;
}

int multiply(int a) {
    return a * 2;
}

Strategy strategies[] = {{add}, {multiply}};
int strategy_count = 2;

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void set_strategy(Context* context, int index) {
    context->strategy = &strategies[index];
}

int execute_strategy(Context* context, int input) {
    return context->strategy->execute(input);
}

int main() {
    srand(time(NULL));
    Context context;
    set_strategy(&context, rand() % strategy_count);
    int result = execute_strategy(&context, 5);
    printf("Result: %d\n", result);
    return 0;
}