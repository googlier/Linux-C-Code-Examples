#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Strategy Interface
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

// Set Strategy
void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute Strategy
int execute_strategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(0));
    int a = rand() % MAX_NUM;
    int b = rand() % MAX_NUM;
    int choice = rand() % 2;

    Context context;
    Strategy add_strategy = {add};
    Strategy sub_strategy = {subtract};

    if (choice == 0) {
        set_strategy(&context, &add_strategy);
    } else {
        set_strategy(&context, &sub_strategy);
    }

    int result = execute_strategy(&context, a, b);
    printf("Result: %d\n", result);

    return 0;
}