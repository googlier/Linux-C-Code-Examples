#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

// Context
typedef struct {
    Strategy* strategy;
    int data;
} Context;

void contextSetStrategy(Context* ctx, Strategy* s) {
    ctx->strategy = s;
}

void contextExecute(Context* ctx) {
    ctx->strategy->execute(ctx->data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Instance: %d\n", singleton->instance);

    Strategy strategies[] = {strategyA, strategyB};
    Context ctx;

    int choice = rand() % 2;
    ctx.data = rand() % 50;

    contextSetStrategy(&ctx, &strategies[choice]);
    contextExecute(&ctx);

    return 0;
}