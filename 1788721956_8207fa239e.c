#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d * 2 = %d\n", x, x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d + 5 = %d\n", x, x + 5);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int x) {
    if (context->strategy != NULL) {
        context->strategy->execute(x);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 100;

    Context context;
    Strategy *strategy;

    if (randomNum % 2 == 0) {
        strategy = malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context, randomNum);

    free(strategy);
    return 0;
}