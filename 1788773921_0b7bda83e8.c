#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

void strategyC(int value) {
    printf("Executing Strategy C with value: %d\n", value);
}

void setStrategy(Strategy *s, int choice) {
    switch(choice) {
        case 1:
            s->execute = strategyA;
            break;
        case 2:
            s->execute = strategyB;
            break;
        case 3:
            s->execute = strategyC;
            break;
        default:
            s->execute = NULL;
            break;
    }
}

// Context
typedef struct Context {
    Strategy strategy;
    void (*run)(int);
} Context;

void runContext(Context *c, int value) {
    if (c->strategy.execute) {
        c->strategy.execute(value);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1; // Randomly choose a strategy (1, 2, or 3)
    
    Context context;
    setStrategy(&context.strategy, choice);
    context.run = runContext;
    
    context.run(&context, 42); // Execute the chosen strategy with a value of 42

    return 0;
}