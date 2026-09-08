#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

// Concrete strategy: addition
typedef struct AdditionStrategy {
    Strategy base;
} AdditionStrategy;

int add(int a, int b) {
    return a + b;
}

// Concrete strategy: subtraction
typedef struct SubtractionStrategy {
    Strategy base;
} SubtractionStrategy;

int subtract(int a, int b) {
    return a - b;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    Context context;
    Strategy* strategy;

    if (choice == 0) {
        AdditionStrategy addition;
        addition.base.execute = add;
        strategy = (Strategy*)&addition;
    } else {
        SubtractionStrategy subtraction;
        subtraction.base.execute = subtract;
        strategy = (Strategy*)&subtraction;
    }

    setStrategy(&context, strategy);
    int result = executeStrategy(&context, a, b);
    printf("Result: %d\n", result);

    return 0;
}