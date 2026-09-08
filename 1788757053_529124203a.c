#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct Context {
    Strategy *strategy;
} Context;

void strategyA(int x) {
    printf("Strategy A executed with value: %d\n", x);
}

void strategyB(int x) {
    printf("Strategy B executed with value: %d\n", x * 2);
}

void contextExecute(Context *context, int value) {
    context->strategy->execute(value);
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

    contextExecute(&context, 10);

    free(context.strategy);

    return 0;
}