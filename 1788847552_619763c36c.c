#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));
    Context context;
    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    if (rand() % 2 == 0) {
        setStrategy(&context, &strategyA);
    } else {
        setStrategy(&context, &strategyB);
    }

    executeStrategy(&context, rand() % 100);
    return 0;
}