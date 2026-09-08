#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int number) {
    printf("Strategy 1: %d * 2 = %d\n", number, number * 2);
}

void strategy2(int number) {
    printf("Strategy 2: %d + 5 = %d\n", number, number + 5);
}

Strategy strategies[] = {strategy1, strategy2};
int strategy_count = 2;

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void Context_setStrategy(Context* context, int strategy_index) {
    if (strategy_index >= 0 && strategy_index < strategy_count) {
        context->strategy = &strategies[strategy_index];
    } else {
        context->strategy = NULL;
    }
}

void Context_execute(Context* context, int number) {
    if (context->strategy != NULL) {
        context->strategy->execute(number);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    Context context;

    // Randomly select a strategy
    int random_strategy = rand() % strategy_count;

    Context_setStrategy(&context, random_strategy);
    Context_execute(&context, random_number);

    return 0;
}