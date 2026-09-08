#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d * 3 = %d\n", num, num * 3);
}

// Context
typedef struct Context {
    Strategy* strategy;
    void (*set_strategy)(Context*, Strategy*);
    void (*execute_strategy)(Context*, int);
} Context;

void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void execute_strategy(Context* context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    context.set_strategy = set_strategy;
    context.execute_strategy = execute_strategy;

    int random_number = rand() % 100;
    int random_strategy = rand() % 2;

    context.set_strategy(&context, &strategies[random_strategy]);
    context.execute_strategy(&context, random_number);

    return 0;
}