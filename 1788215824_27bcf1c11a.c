#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* get_instance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
        instance->instance_count = 1;
    } else {
        instance->instance_count++;
    }
    if (instance->instance_count > MAX_INSTANCE) {
        fprintf(stderr, "Too many instances created\n");
        exit(1);
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

void execute_strategy(int strategy_index) {
    if (strategy_index >= 0 && strategy_index < sizeof(strategies) / sizeof(strategies[0])) {
        strategies[strategy_index].execute();
    } else {
        printf("Invalid strategy index\n");
    }
}

int main() {
    Singleton* singleton = get_instance();
    printf("Singleton value: %d\n", singleton->value);

    execute_strategy(rand() % 2);

    return 0;
}