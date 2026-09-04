#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(void);
} Strategy;

typedef struct {
    Strategy *strategy;
} Context;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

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

int main() {
    srand(time(0));
    Context context;
    Strategy strategies[] = { {strategyA}, {strategyB} };
    int randomIndex = rand() % 2;

    setStrategy(&context, &strategies[randomIndex]);
    executeStrategy(&context);

    return 0;
}