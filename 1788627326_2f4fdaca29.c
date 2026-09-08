#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* (*factory_function)() = NULL;

void* create_instance() {
    return factory_function();
}

void set_factory_function(void* (*func)()) {
    factory_function = func;
}

typedef struct {
    void (*method)();
} Strategy;

Strategy* create_strategy(void (*method)()) {
    Strategy* strategy = malloc(sizeof(Strategy));
    strategy->method = method;
    return strategy;
}

void strategy_method() {
    printf("Strategy method called\n");
}

int main() {
    srand(time(NULL));
    if (rand() % 2 == 0) {
        set_factory_function(create_strategy(strategy_method));
    } else {
        set_factory_function(create_strategy(strategy_method));
    }

    Strategy* instance = (Strategy*)create_instance();
    instance->method();

    return 0;
}