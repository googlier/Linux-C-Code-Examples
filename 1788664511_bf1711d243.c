#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void addOperation(int x) {
    Singleton* instance = getInstance();
    instance->value += x;
}

void subtractOperation(int x) {
    Singleton* instance = getInstance();
    instance->value -= x;
}

void setStrategy(Strategy* strategy, int operation) {
    if (operation == 1) {
        strategy->execute = addOperation;
    } else if (operation == 2) {
        strategy->execute = subtractOperation;
    }
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void executeStrategy(Context* context, int operation, int value) {
    setStrategy(context->strategy, operation);
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Context context = { .strategy = malloc(sizeof(Strategy)) };
    int operation = rand() % 2 + 1;
    int value = rand() % 100;

    executeStrategy(&context, operation, value);

    printf("Singleton Value: %d\n", getInstance()->value);

    free(context.strategy);
    return 0;
}