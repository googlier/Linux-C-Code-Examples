#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecuteStrategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Singleton *singleton = getInstance();
    singleton->value = rand() % 100;

    Strategy *strategy = (choice == 0) ? (Strategy*)strategyA : (Strategy*)strategyB;
    Context context;
    contextSetStrategy(&context, strategy);

    contextExecuteStrategy(&context, singleton->value);

    return 0;
}