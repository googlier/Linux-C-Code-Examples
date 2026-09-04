#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

// Strategy interface
typedef struct {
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
typedef struct {
    Strategy *strategy;
    int a;
    int b;
} Context;

// Set strategy
void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy
int executeStrategy(Context *context) {
    return context->strategy->execute(context->a, context->b);
}

int main() {
    srand(time(NULL));
    Context context;
    int a = rand() % MAX;
    int b = rand() % MAX;

    printf("Random numbers: %d and %d\n", a, b);

    // Randomly choose a strategy
    if (rand() % 2 == 0) {
        Strategy addStrategy = {add};
        setStrategy(&context, &addStrategy);
        printf("Result: %d\n", executeStrategy(&context));
    } else {
        Strategy subStrategy = {subtract};
        setStrategy(&context, &subStrategy);
        printf("Result: %d\n", executeStrategy(&context));
    }

    return 0;
}