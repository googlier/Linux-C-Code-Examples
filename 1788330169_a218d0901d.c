#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1
typedef struct StrategyA {
    void (*execute)(int);
} StrategyA;

void StrategyA_execute(StrategyA *self, int data) {
    printf("Strategy A: %d * 2 = %d\n", data, data * 2);
}

// Concrete strategy 2
typedef struct StrategyB {
    void (*execute)(int);
} StrategyB;

void StrategyB_execute(StrategyB *self, int data) {
    printf("Strategy B: %d + 10 = %d\n", data, data + 10);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void Context_set_strategy(Context *self, Strategy *strategy) {
    self->strategy = strategy;
}

void Context_execute(Context *self, int data) {
    self->strategy->execute(self->strategy, data);
}

int main() {
    srand(time(0));
    int data = rand() % MAX;

    Context context;
    StrategyA strategyA;
    StrategyB strategyB;

    strategyA.execute = StrategyA_execute;
    strategyB.execute = StrategyB_execute;

    Context_set_strategy(&context, &strategyA);
    Context_execute(&context, data);

    Context_set_strategy(&context, &strategyB);
    Context_execute(&context, data);

    return 0;
}