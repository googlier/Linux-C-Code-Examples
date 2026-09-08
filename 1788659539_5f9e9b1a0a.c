#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

// Concrete strategy 1
int add(int a, int b) {
    return a + b;
}

// Concrete strategy 2
int multiply(int a, int b) {
    return a * b;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set strategy
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy
int execute(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));

    Context* context = (Context*)malloc(sizeof(Context));
    Strategy* strategy;

    // Randomly select strategy
    int randomChoice = rand() % 2;
    if (randomChoice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = add;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = multiply;
    }

    setStrategy(context, strategy);

    int a = rand() % 100;
    int b = rand() % 100;

    int result = execute(context, a, b);

    printf("Result of %d %s %d = %d\n", a, randomChoice ? "*" : "+", b, result);

    free(strategy);
    free(context);

    return 0;
}