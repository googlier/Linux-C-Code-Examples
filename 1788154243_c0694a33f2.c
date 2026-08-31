#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
static int instance_count = 0;
static int *shared_resource = NULL;

int* get_shared_resource() {
    if (instance_count < MAX_INSTANCE) {
        if (shared_resource == NULL) {
            shared_resource = (int*)malloc(sizeof(int));
            *shared_resource = 0;
        }
        instance_count++;
    }
    return shared_resource;
}

// Strategy Pattern
typedef struct strategy {
    void (*execute)();
} strategy_t;

void strategy_a() {
    int *resource = get_shared_resource();
    (*resource)++;
    printf("Strategy A: Resource = %d\n", *resource);
}

void strategy_b() {
    int *resource = get_shared_resource();
    (*resource) += 2;
    printf("Strategy B: Resource = %d\n", *resource);
}

void strategy_c() {
    int *resource = get_shared_resource();
    (*resource) += 3;
    printf("Strategy C: Resource = %d\n", *resource);
}

strategy_t strategies[] = {strategy_a, strategy_b, strategy_c};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Context Pattern
typedef struct context {
    strategy_t *strategy;
} context_t;

void set_strategy(context_t *ctx, int index) {
    if (index >= 0 && index < strategy_count) {
        ctx->strategy = &strategies[index];
    }
}

void execute_strategy(context_t *ctx) {
    if (ctx->strategy) {
        ctx->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    context_t ctx;
    set_strategy(&ctx, rand() % strategy_count);
    execute_strategy(&ctx);
    return 0;
}