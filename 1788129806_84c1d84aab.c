```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
typedef struct {
    Strategy strategy;
    int data;
} StrategyA;

void executeA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

// Concrete strategy B
typedef struct {
    Strategy strategy;
    int data;
} StrategyB;

void executeB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context
typedef struct {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(0));

    Context context;

    // Choose a random strategy
    if (rand() % 2 == 0) {
        StrategyA strategyA = {executeA, 10};
        setStrategy(&context, (Strategy *)&strategyA);
    } else {
        StrategyB strategyB = {executeB, 20};
        setStrategy(&context, (Strategy *)&strategyB);
    }

    // Execute the strategy
    executeStrategy(&context, 5);

    return 0;
}
```