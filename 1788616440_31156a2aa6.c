#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.value == 0) {
        instance.get_value = &instance.value;
        instance.set_value = &instance.value;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B: %d\n", value);
}

// Context
typedef struct {
    Strategy* strategy;
    void (*set_strategy)(Strategy*);
    void (*execute_strategy)(int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int value = rand() % 100;

    // Set strategy randomly
    if (rand() % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context, value);

    free(strategy);

    return 0;
}