#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
typedef struct StrategyA {
    Strategy base;
    int a;
} StrategyA;

// Concrete Strategy B
typedef struct StrategyB {
    Strategy base;
    int b;
} StrategyB;

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

// Strategy A Implementation
void strategyA_execute(Strategy *self, int data) {
    StrategyA *s = (StrategyA *)self;
    printf("Executing Strategy A with data: %d\n", data + s->a);
}

// Strategy B Implementation
void strategyB_execute(Strategy *self, int data) {
    StrategyB *s = (StrategyB *)self;
    printf("Executing Strategy B with data: %d\n", data * s->b);
}

// Initialize Strategy A
void strategyA_init(StrategyA *s, int a) {
    s->base.execute = strategyA_execute;
    s->a = a;
}

// Initialize Strategy B
void strategyB_init(StrategyB *s, int b) {
    s->base.execute = strategyB_execute;
    s->b = b;
}

// Context Initialization
void context_init(Context *c, Strategy *strategy) {
    c->strategy = strategy;
}

// Set Strategy
void context_set_strategy(Context *c, Strategy *strategy) {
    c->strategy = strategy;
}

// Execute Context
void context_execute(Context *c, int data) {
    c->strategy->execute(c->strategy, data);
}

int main() {
    srand(time(NULL));

    Context context;
    StrategyA strategyA;
    StrategyB strategyB;

    strategyA_init(&strategyA, rand() % 10 + 1);
    strategyB_init(&strategyB, rand() % 5 + 1);

    context_init(&context, (Strategy *)&strategyA);

    context_execute(&context, 10);

    context_set_strategy(&context, (Strategy *)&strategyB);

    context_execute(&context, 10);

    return 0;
}