#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy* getStrategy(int type) {
    if (type == 0) {
        Strategy* s = (Strategy*)malloc(sizeof(Strategy));
        s->execute = strategyA;
        return s;
    } else {
        Strategy* s = (Strategy*)malloc(sizeof(Strategy));
        s->execute = strategyB;
        return s;
    }
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecuteStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Context context;
    contextSetStrategy(&context, getStrategy(choice));
    contextExecuteStrategy(&context);

    return 0;
}