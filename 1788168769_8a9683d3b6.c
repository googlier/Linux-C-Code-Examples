#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { { strategyA }, { strategyB } };

// Context Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    setStrategy(&context, rand() % 2);
    executeStrategy(&context);

    return 0;
}