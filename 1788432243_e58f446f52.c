#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* get_instance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.get_data = (int (*)(void)) &instance.data;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy_a(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategy_b(int x) {
    printf("Strategy B: %d\n", x + 10);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
    void (*set_strategy)(Strategy*);
    void (*execute_strategy)(int);
} Context;

void context_set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void context_execute_strategy(Context* context, int x) {
    if (context->strategy) {
        context->strategy->execute(x);
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy* strategy = (Strategy*) malloc(sizeof(Strategy));
    strategy->execute = strategy_a;

    context_set_strategy(&context, strategy);
    context_execute_strategy(&context, get_instance()->get_data());

    strategy->execute = strategy_b;
    context_execute_strategy(&context, get_instance()->get_data());

    free(strategy);
    return 0;
}