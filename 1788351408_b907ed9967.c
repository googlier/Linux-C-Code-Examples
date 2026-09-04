#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context
typedef struct {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));
    Context context;

    // Randomly select strategy
    if (rand() % 2 == 0) {
        Strategy strategyA = {strategyA};
        setStrategy(&context, &strategyA);
    } else {
        Strategy strategyB = {strategyB};
        setStrategy(&context, &strategyB);
    }

    // Execute the selected strategy
    executeStrategy(&context);

    return 0;
}