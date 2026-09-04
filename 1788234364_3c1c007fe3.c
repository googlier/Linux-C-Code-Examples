#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 5 = %d\n", value, value + 5);
}

Strategy strategies[] = {strategyA, strategyB};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void set_strategy(Context *context, int index) {
    context->strategy = &strategies[index];
}

void execute_strategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(0));
    Context context;
    int strategy_index = rand() % strategy_count;
    int value = rand() % 100;

    set_strategy(&context, strategy_index);
    execute_strategy(&context, value);

    return 0;
}