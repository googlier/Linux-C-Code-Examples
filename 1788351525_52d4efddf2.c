#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;
void* get_instance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        return malloc(1);
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct strategy {
    void (*execute)();
} strategy_t;

void strategy_a() {
    printf("Executing strategy A\n");
}

void strategy_b() {
    printf("Executing strategy B\n");
}

strategy_t strategies[] = {strategy_a, strategy_b};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Context Design Pattern
typedef struct context {
    strategy_t* strategy;
} context_t;

void set_strategy(context_t* context, int index) {
    if (index >= 0 && index < strategy_count) {
        context->strategy = &strategies[index];
    } else {
        context->strategy = NULL;
    }
}

void execute_strategy(context_t* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int strategy_index = rand() % strategy_count;

    context_t context;
    set_strategy(&context, strategy_index);

    execute_strategy(&context);

    return 0;
}