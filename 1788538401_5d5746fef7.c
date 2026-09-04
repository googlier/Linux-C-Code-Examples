#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context
typedef struct {
    Strategy *strategy;
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecute(Context *context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy *strategy;

    int randomStrategy = rand() % 2;
    if (randomStrategy == 0) {
        strategy = &(Strategy){strategyA};
    } else {
        strategy = &(Strategy){strategyB};
    }

    contextSetStrategy(&context, strategy);
    contextExecute(&context, 42);

    return 0;
}