#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

// Strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1
void strategy1(int data) {
    printf("Executing strategy 1: %d\n", data * data);
}

// Concrete strategy 2
void strategy2(int data) {
    printf("Executing strategy 2: %d\n", data * data * data);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy* strategies[] = {&strategy1, &strategy2};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int data = rand() % 10 + 1;
    int selectedStrategy = rand() % numStrategies;

    setStrategy(&context, strategies[selectedStrategy]);
    executeStrategy(&context, data);

    return 0;
}