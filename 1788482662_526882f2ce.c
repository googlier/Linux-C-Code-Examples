#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy: Add 5
void addFive(int num) {
    printf("Result: %d\n", num + 5);
}

// Concrete strategy: Multiply by 2
void multiplyByTwo(int num) {
    printf("Result: %d\n", num * 2);
}

// Context struct
typedef struct Context {
    Strategy* strategy;
    int number;
} Context;

// Set strategy in context
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy in context
void executeStrategy(Context* context) {
    context->strategy->execute(context->number);
}

int main() {
    srand(time(NULL));

    Context context;
    context.number = rand() % 100;

    Strategy strategies[] = { {addFive}, {multiplyByTwo} };
    int strategyIndex = rand() % 2;

    setStrategy(&context, &strategies[strategyIndex]);
    executeStrategy(&context);

    return 0;
}