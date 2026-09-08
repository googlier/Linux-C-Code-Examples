#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
typedef struct {
    Strategy base;
} StrategyA;

void strategyA_execute(Strategy *self, int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

// Concrete strategy B
typedef struct {
    Strategy base;
} StrategyB;

void strategyB_execute(Strategy *self, int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Context
typedef struct {
    Strategy *strategy;
} Context;

void context_set_strategy(Context *self, Strategy *strategy) {
    self->strategy = strategy;
}

void context_execute(Context *self, int value) {
    self->strategy->execute(self->strategy, value);
}

// Factory
Strategy* strategy_factory(int type) {
    Strategy *strategy = NULL;
    if (type == 1) {
        strategy = (Strategy*)malloc(sizeof(StrategyA));
        ((StrategyA*)strategy)->base.execute = strategyA_execute;
    } else if (type == 2) {
        strategy = (Strategy*)malloc(sizeof(StrategyB));
        ((StrategyB*)strategy)->base.execute = strategyB_execute;
    }
    return strategy;
}

// Main
int main() {
    srand(time(NULL));
    Context context;
    Strategy *strategy;

    int type = rand() % 2 + 1;
    strategy = strategy_factory(type);

    context_set_strategy(&context, strategy);
    context_execute(&context, 42);

    free(strategy);
    return 0;
}