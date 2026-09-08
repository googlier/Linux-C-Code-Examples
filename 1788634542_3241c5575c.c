#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num * num * num);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(NULL));

    // Create strategies
    Strategy strategyAObj = {strategyA};
    Strategy strategyBObj = {strategyB};

    // Create context
    Context context;
    setStrategy(&context, &strategyAObj);

    // Randomly select strategy
    int randomNum = rand() % 2;
    if (randomNum == 0) {
        setStrategy(&context, &strategyAObj);
    } else {
        setStrategy(&context, &strategyBObj);
    }

    // Execute strategy
    executeStrategy(&context, 5);

    return 0;
}