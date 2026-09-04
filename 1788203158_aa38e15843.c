#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_OF(type, name) ((type*) ((name)->instance))

typedef struct {
    void* instance;
    size_t size;
} Singleton;

Singleton* create_singleton(size_t size) {
    Singleton* singleton = (Singleton*) malloc(sizeof(Singleton));
    singleton->instance = malloc(size);
    singleton->size = size;
    return singleton;
}

void delete_singleton(Singleton* singleton) {
    free(singleton->instance);
    free(singleton);
}

// Strategy Design Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* get_strategy(char* operation) {
    if (strcmp(operation, "add") == 0) {
        Strategy* strategy = (Strategy*) malloc(sizeof(Strategy));
        strategy->operation = add;
        return strategy;
    } else if (strcmp(operation, "subtract") == 0) {
        Strategy* strategy = (Strategy*) malloc(sizeof(Strategy));
        strategy->operation = subtract;
        return strategy;
    }
    return NULL;
}

void delete_strategy(Strategy* strategy) {
    free(strategy);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

Context* create_context(Strategy* strategy) {
    Context* context = (Context*) malloc(sizeof(Context));
    context->strategy = strategy;
    return context;
}

void delete_context(Context* context) {
    delete_strategy(context->strategy);
    free(context);
}

int execute(Context* context, int a, int b) {
    return context->strategy->operation(a, b);
}

int main() {
    srand(time(NULL));
    char* operation = (rand() % 2 == 0) ? "add" : "subtract";
    Strategy* strategy = get_strategy(operation);
    Context* context = create_context(strategy);
    int a = rand() % 100;
    int b = rand() % 100;
    int result = execute(context, a, b);
    printf("Result of %s %d and %d is %d\n", operation, a, b, result);
    delete_context(context);
    delete_strategy(strategy);
    return 0;
}