#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* data) {
    printf("Executing Strategy A\n");
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] * 2;
    }
}

void strategyB(int* data) {
    printf("Executing Strategy B\n");
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] + 5;
    }
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Context
typedef struct {
    Strategy* strategy;
    int data[SIZE];
} Context;

void contextExecute(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));
    Context context;
    context.strategy = &strategies[rand() % strategyCount];

    for (int i = 0; i < SIZE; i++) {
        context.data[i] = rand() % 10;
    }

    printf("Initial data: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", context.data[i]);
    }
    printf("\n");

    contextExecute(&context);

    printf("Processed data: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", context.data[i]);
    }
    printf("\n");

    return 0;
}