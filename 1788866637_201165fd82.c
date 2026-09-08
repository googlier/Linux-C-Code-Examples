#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
static int* getInstance() {
    if (instance == 0) {
        instance = 1;
        return &instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Class
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* ctx, Strategy* strategy) {
    ctx->strategy = strategy;
}

void executeStrategy(Context* ctx) {
    if (ctx->strategy != NULL) {
        (ctx->strategy->execute)();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Strategy strategies[2] = { {strategyA}, {strategyB} };
    Context ctx;

    if (choice == 0) {
        setStrategy(&ctx, &strategies[0]);
    } else {
        setStrategy(&ctx, &strategies[1]);
    }

    executeStrategy(&ctx);

    return 0;
}