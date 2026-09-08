#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct {
    void (*execute)();
} Strategy;

// Concrete Strategy 1
typedef struct {
    Strategy base;
} StrategyA;

void strategyA_execute(Strategy *self) {
    printf("Executing Strategy A\n");
}

StrategyA strategyA = {strategyA_execute};

// Concrete Strategy 2
typedef struct {
    Strategy base;
} StrategyB;

void strategyB_execute(Strategy *self) {
    printf("Executing Strategy B\n");
}

StrategyB strategyB = {strategyB_execute};

// Context
typedef struct {
    Strategy *strategy;
} Context;

void context_setStrategy(Context *self, Strategy *strategy) {
    self->strategy = strategy;
}

void context_execute(Context *self) {
    if (self->strategy) {
        self->strategy->execute(self->strategy);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    Context context;
    srand(time(NULL));

    int choice = rand() % 2;
    if (choice == 0) {
        context_setStrategy(&context, (Strategy *)&strategyA);
    } else {
        context_setStrategy(&context, (Strategy *)&strategyB);
    }

    context_execute(&context);

    return 0;
}