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

Strategy strategies[] = {strategyA, strategyB};

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, int choice) {
    context->strategy = &strategies[choice % 2];
}

void executeStrategy(Context *context) {
    if (context->strategy) {
        context->strategy->execute();
    }
}

int main(void) {
    srand(time(NULL));

    Context context;

    setStrategy(&context, rand());

    executeStrategy(&context);

    return 0;
}