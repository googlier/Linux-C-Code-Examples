#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1
void strategy1Execute(int data) {
    printf("Executing strategy 1 with data: %d\n", data * 2);
}

Strategy strategy1 = {strategy1Execute};

// Concrete strategy 2
void strategy2Execute(int data) {
    printf("Executing strategy 2 with data: %d\n", data + 10);
}

Strategy strategy2 = {strategy2Execute};

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));
    Context context;
    Strategy* strategies[] = {&strategy1, &strategy2};
    int randomStrategyIndex = rand() % 2;
    contextSetStrategy(&context, strategies[randomStrategyIndex]);
    contextExecute(&context, 5);
    return 0;
}