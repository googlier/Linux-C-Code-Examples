#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void executeStrategyA() {
    printf("Executing Strategy A\n");
}

void executeStrategyB() {
    printf("Executing Strategy B\n");
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeContext(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;
    if (choice == 0) {
        strategy->execute = executeStrategyA;
    } else {
        strategy->execute = executeStrategyB;
    }

    Context* context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);
    executeContext(context);

    free(singleton);
    free(strategy);
    free(context);

    return 0;
}