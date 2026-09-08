#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete Strategy 1
typedef struct ConcreteStrategyA {
    Strategy base;
    int value;
} ConcreteStrategyA;

void executeA(void) {
    printf("Executing Strategy A with value: %d\n", ((ConcreteStrategyA *)this)->value);
}

// Concrete Strategy 2
typedef struct ConcreteStrategyB {
    Strategy base;
    int value;
} ConcreteStrategyB;

void executeB(void) {
    printf("Executing Strategy B with value: %d\n", ((ConcreteStrategyB *)this)->value);
}

// Context
typedef struct Context {
    Strategy *strategy;
    int value;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void setValue(Context *context, int value) {
    context->value = value;
}

void executeStrategy(Context *context) {
    ((Strategy *)context->strategy)->execute();
}

int main() {
    srand(time(NULL));

    ConcreteStrategyA strategyA = {{executeA}, rand() % 100};
    ConcreteStrategyB strategyB = {{executeB}, rand() % 100};

    Context context = {NULL, 0};

    if (rand() % 2 == 0) {
        setStrategy(&context, (Strategy *)&strategyA);
    } else {
        setStrategy(&context, (Strategy *)&strategyB);
    }

    setValue(&context, rand() % 100);

    executeStrategy(&context);

    return 0;
}