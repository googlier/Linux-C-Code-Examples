#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete Strategy A
typedef struct StrategyA {
    Strategy super;
    int multiplier;
} StrategyA;

void strategyA_execute(Strategy *s, int value) {
    StrategyA *sa = (StrategyA *)s;
    printf("Strategy A: %d * %d = %d\n", value, sa->multiplier, value * sa->multiplier);
}

// Concrete Strategy B
typedef struct StrategyB {
    Strategy super;
    int divisor;
} StrategyB;

void strategyB_execute(Strategy *s, int value) {
    StrategyB *sb = (StrategyB *)s;
    printf("Strategy B: %d / %d = %.2f\n", value, sb->divisor, (float)value / sb->divisor);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void context_set_strategy(Context *c, Strategy *s) {
    c->strategy = s;
}

void context_execute(Context *c, int value) {
    c->strategy->execute(c->strategy, value);
}

int main() {
    srand(time(0));
    int value = rand() % 100;

    Context context;
    StrategyA strategyA = {{strategyA_execute}, 3};
    StrategyB strategyB = {{strategyB_execute}, 5};

    context_set_strategy(&context, (Strategy *)&strategyA);
    context_execute(&context, value);

    context_set_strategy(&context, (Strategy *)&strategyB);
    context_execute(&context, value);

    return 0;
}