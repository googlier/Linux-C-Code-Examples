```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy for operation A
typedef struct StrategyA {
    Strategy base;
    int value;
} StrategyA;

// Concrete strategy for operation B
typedef struct StrategyB {
    Strategy base;
    int value;
} StrategyB;

// Context struct to hold the strategy
typedef struct Context {
    Strategy *strategy;
} Context;

// Function to execute strategy A
void executeA(void) {
    printf("Executing Operation A\n");
}

// Function to execute strategy B
void executeB(void) {
    printf("Executing Operation B\n");
}

// Function to set strategy in context
void setStrategy(Context *ctx, Strategy *strategy) {
    ctx->strategy = strategy;
}

// Function to execute the strategy in context
void executeStrategy(Context *ctx) {
    ctx->strategy->execute();
}

// Main function to demonstrate strategy pattern
int main() {
    srand(time(NULL));
    Context ctx;

    // Initialize strategy A with a random value
    StrategyA strategyA = {{executeA}, rand() % 100};
    // Initialize strategy B with a random value
    StrategyB strategyB = {{executeB}, rand() % 100};

    // Randomly select and set the strategy in context
    if (rand() % 2 == 0) {
        setStrategy(&ctx, (Strategy *)&strategyA);
    } else {
        setStrategy(&ctx, (Strategy *)&strategyB);
    }

    // Execute the strategy
    executeStrategy(&ctx);

    return 0;
}
```