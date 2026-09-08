#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void execute_strategy(Context* context, int value) {
    context->strategy->execute(value);
}

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 5);
}

void strategyC(int value) {
    printf("Strategy C: %d\n", value * value);
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Context context;

    int random_strategy = rand() % 3;
    switch (random_strategy) {
        case 0:
            context.strategy = (Strategy*)malloc(sizeof(Strategy));
            context.strategy->execute = strategyA;
            break;
        case 1:
            context.strategy = (Strategy*)malloc(sizeof(Strategy));
            context.strategy->execute = strategyB;
            break;
        case 2:
            context.strategy = (Strategy*)malloc(sizeof(Strategy));
            context.strategy->execute = strategyC;
            break;
    }

    execute_strategy(&context, random_value);

    free(context.strategy);
    return 0;
}