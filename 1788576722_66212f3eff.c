#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    static int created = 0;

    if (created < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        created++;
    }

    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));

    // Singleton
    Singleton* singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy
    Strategy strategies[2] = { {strategyA}, {strategyB} };
    int randomStrategy = rand() % 2;
    Strategy* chosenStrategy = &strategies[randomStrategy];

    // Context
    Context context;
    setStrategy(&context, chosenStrategy);
    executeStrategy(&context);

    return 0;
}