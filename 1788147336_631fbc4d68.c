#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategy1() {
    Singleton* instance = getInstance();
    printf("Strategy 1: Value is %d\n", instance->value);
}

void strategy2() {
    Singleton* instance = getInstance();
    printf("Strategy 2: Value is %d\n", instance->value * 2);
}

// Context Class
typedef struct {
    Strategy strategy;
} Context;

void executeStrategy(Context* context) {
    context->strategy();
}

int main() {
    srand(time(0));

    Context context;
    context.strategy = strategy1;

    for (int i = 0; i < 5; i++) {
        executeStrategy(&context);
        context.strategy = (i % 2 == 0) ? strategy1 : strategy2;
    }

    return 0;
}