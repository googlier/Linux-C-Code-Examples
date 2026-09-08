#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

void strategyC(int data) {
    printf("Strategy C: %d\n", data * -1);
}

// Context using Strategy Pattern
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    void (*executeStrategy)(struct Context*, int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategies[] = { {strategyA}, {strategyB}, {strategyC} };
    int strategyIndex = rand() % 3;

    setStrategy(&context, &strategies[strategyIndex]);
    executeStrategy(&context, rand() % 100);

    return 0;
}