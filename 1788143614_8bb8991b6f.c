```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void StrategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecute(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = rand() % 100;

    // Strategy Pattern Usage
    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = (Strategy*)&StrategyA;
    } else {
        strategy = (Strategy*)&StrategyB;
    }

    // Context Pattern Usage
    Context context;
    ContextSetStrategy(&context, strategy);
    ContextExecute(&context, singletonInstance->value);

    return 0;
}
```