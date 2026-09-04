#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE Singleton getInstance()

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(int val) {
    INSTANCE->value = val;
}

int getValue() {
    return INSTANCE->value;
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

// Context Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *ctx, Strategy *strat) {
    ctx->strategy = strat;
}

void executeStrategy(Context *ctx) {
    ctx->strategy->execute();
}

int main() {
    srand(time(NULL));

    Context ctx;
    Strategy *strategy;

    if (rand() % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    setStrategy(&ctx, strategy);

    setValue(rand() % 100);

    printf("Value: %d\n", getValue());

    executeStrategy(&ctx);

    free(strategy);

    return 0;
}