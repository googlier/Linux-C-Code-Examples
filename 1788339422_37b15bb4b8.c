#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int number) {
    printf("Strategy A: %d * 2 = %d\n", number, number * 2);
}

void strategyB(int number) {
    printf("Strategy B: %d + 10 = %d\n", number, number + 10);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int number) {
    context->strategy->execute(number);
}

int main() {
    srand(time(0));
    Context context;
    Strategy *strategy;

    int choice = rand() % 2;
    if (choice == 0) {
        strategy = (Strategy *)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy *)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context, 5);

    free(strategy);
    return 0;
}