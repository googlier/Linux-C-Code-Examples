#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int x) {
    return x + 1;
}

int multiplyByTwo(int x) {
    return x * 2;
}

Strategy* createStrategy(int operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (operation == 1) {
        strategy->execute = addOne;
    } else {
        strategy->execute = multiplyByTwo;
    }
    return strategy;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int x) {
    return context->strategy->execute(x);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy* strategy = createStrategy(rand() % 2 + 1);
    setStrategy(&context, strategy);

    int result = executeStrategy(&context, 5);
    printf("Result: %d\n", result);

    free(strategy);
    return 0;
}