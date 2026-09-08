#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int *shared_resource = NULL;

int get_shared_resource() {
    if (shared_resource == NULL) {
        shared_resource = (int *)malloc(sizeof(int));
        *shared_resource = 0;
    }
    return *shared_resource;
}

void set_shared_resource(int value) {
    if (shared_resource != NULL) {
        *shared_resource = value;
    }
}

// Strategy Pattern
typedef void (*Strategy)();

void strategy_a() {
    int value = get_shared_resource();
    set_shared_resource(value + 1);
}

void strategy_b() {
    int value = get_shared_resource();
    set_shared_resource(value * 2);
}

// Context Pattern
typedef struct {
    Strategy strategy;
} Context;

void execute_strategy(Context *context) {
    if (context != NULL && context->strategy != NULL) {
        context->strategy();
    }
}

int main() {
    srand(time(NULL));

    Context context;
    context.strategy = (rand() % 2 == 0) ? strategy_a : strategy_b;

    for (int i = 0; i < 5; i++) {
        execute_strategy(&context);
        printf("Shared Resource: %d\n", get_shared_resource());
    }

    free(shared_resource);

    return 0;
}