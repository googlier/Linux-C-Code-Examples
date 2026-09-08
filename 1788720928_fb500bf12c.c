#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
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

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main(void) {
    srand(time(NULL));
    Context context;
    Strategy *strategyArray[3] = {strategyA, strategyB, strategyC};
    int randomIndex = rand() % 3;

    setStrategy(&context, strategyArray[randomIndex]);
    executeStrategy(&context);

    return 0;
}