#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A with x: %d\n", x);
}

void strategyB(int x) {
    printf("Executing strategy B with x: %d\n", x);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int choice) {
    if (choice >= 0 && choice < strategyCount) {
        context->strategy = &strategies[choice];
    }
}

void executeStrategy(Context* context, int x) {
    if (context->strategy) {
        context->strategy->execute(x);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));
    Context context;
    int choice = rand() % strategyCount;

    setStrategy(&context, choice);
    executeStrategy(&context, 42);

    return 0;
}