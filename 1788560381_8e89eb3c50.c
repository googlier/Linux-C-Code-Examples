#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

void strategyC(void) {
    printf("Executing Strategy C\n");
}

Strategy strategies[] = {strategyA, strategyB, strategyC};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int index) {
    if (index >= 0 && index < strategyCount) {
        context->strategy = &strategies[index];
    }
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main(void) {
    srand(time(NULL));
    Context context;
    setStrategy(&context, rand() % strategyCount);
    executeStrategy(&context);
    return 0;
}