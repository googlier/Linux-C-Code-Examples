#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d * 2 = %d\n", data, data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d + 5 = %d\n", data, data + 5);
}

// Context
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    context->strategy.execute(data);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategy;

    int random_number = rand() % MAX;

    if (random_number % 2 == 0) {
        strategy.execute = strategyA;
    } else {
        strategy.execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context, random_number);

    return 0;
}