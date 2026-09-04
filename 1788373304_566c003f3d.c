#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

// Context using Strategy
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;

    Context context;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    return 0;
}