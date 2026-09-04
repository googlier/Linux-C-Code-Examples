#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy Strategy;
typedef struct Context Context;

struct Strategy {
    void (*execute)(Strategy*);
};

struct Context {
    Strategy* strategy;
    int number;
};

void strategyA(Strategy* self) {
    printf("Strategy A executed with number: %d\n", self->number);
}

void strategyB(Strategy* self) {
    printf("Strategy B executed with number: %d\n", self->number);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->strategy);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Context context;
    Strategy strategyA = { strategyA };
    Strategy strategyB = { strategyB };

    setStrategy(&context, &strategyA);
    context.number = singletonInstance->data;
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    context.number = singletonInstance->data;
    executeStrategy(&context);

    return 0;
}