#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void strategyC() {
    printf("Executing strategy C\n");
}

Strategy* createStrategy(char type) {
    if (type == 'A') {
        return (Strategy*)malloc(sizeof(Strategy));
        ((Strategy*)malloc(sizeof(Strategy)))->execute = strategyA;
    } else if (type == 'B') {
        return (Strategy*)malloc(sizeof(Strategy));
        ((Strategy*)malloc(sizeof(Strategy)))->execute = strategyB;
    } else if (type == 'C') {
        return (Strategy*)malloc(sizeof(Strategy));
        ((Strategy*)malloc(sizeof(Strategy)))->execute = strategyC;
    }
    return NULL;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    char type = 'A' + rand() % 3; // Randomly choose between A, B, C
    Context context;
    setStrategy(&context, createStrategy(type));
    executeStrategy(&context);
    return 0;
}