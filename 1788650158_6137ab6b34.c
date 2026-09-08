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

Strategy strategies[] = { {strategyA}, {strategyB} };

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int index) {
    context->strategy = &strategies[index % 2];
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    Context context;
    setStrategy(&context, rand() % 2);
    executeStrategy(&context);
    return 0;
}