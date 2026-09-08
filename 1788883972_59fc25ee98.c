#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy A
void strategyA(int data) {
    printf("Executing Strategy A: %d\n", data * 2);
}

// Concrete strategy B
void strategyB(int data) {
    printf("Executing Strategy B: %d\n", data * 3);
}

// Context
typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Context context = {0, randomData};

    // Randomly choose strategy A or B
    Strategy *strategy = (rand() % 2 == 0) ? (Strategy *)&strategyA : (Strategy *)&strategyB;

    setStrategy(&context, strategy);
    executeStrategy(&context);

    return 0;
}