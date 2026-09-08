#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num + 10);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int num) {
    context->strategy->execute(num);
}

int main() {
    Context context;
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    if (singleton->value % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context, singleton->value);

    free(strategy);
    return 0;
}