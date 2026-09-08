#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern

typedef struct Strategy {
    void (*execute)(void);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

void contextExecute(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));
    Context context;
    int choice = rand() % 2;

    if (choice == 0) {
        context.strategy = (Strategy*)malloc(sizeof(Strategy));
        context.strategy->execute = strategyA;
    } else {
        context.strategy = (Strategy*)malloc(sizeof(Strategy));
        context.strategy->execute = strategyB;
    }

    contextExecute(&context);

    free(context.strategy);
    return 0;
}