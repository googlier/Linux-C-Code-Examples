#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategyA(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = arr[i] * 2;
    }
}

void strategyB(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = arr[i] + 5;
    }
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* ctx, Strategy* s) {
    ctx->strategy = s;
}

void contextExecute(Context* ctx, int* arr) {
    ctx->strategy->execute(arr);
}

int main() {
    srand(time(NULL));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    Context ctx;
    contextSetStrategy(&ctx, &strategyA);
    contextExecute(&ctx, arr);

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    contextSetStrategy(&ctx, &strategyB);
    contextExecute(&ctx, arr);

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}