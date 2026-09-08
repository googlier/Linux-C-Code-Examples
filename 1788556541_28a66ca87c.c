#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX_VALUE;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void executeStrategy(Context* context) {
    context->strategy->execute(context->value);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB};
    Context context;

    context.value = singleton->value;
    context.strategy = strategies[rand() % 2];

    executeStrategy(&context);

    return 0;
}