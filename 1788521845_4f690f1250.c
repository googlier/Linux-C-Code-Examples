#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeA(int value) {
    printf("Strategy A: %d\n", value);
}

void executeB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context
typedef struct {
    Strategy* strategy;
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
    Strategy strategyA = {executeA};
    Strategy strategyB = {executeB};

    setStrategy(&context, &strategyA);
    executeStrategy(&context, getInstance()->value);

    setStrategy(&context, &strategyB);
    executeStrategy(&context, getInstance()->value);

    return 0;
}