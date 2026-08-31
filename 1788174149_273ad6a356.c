#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instanceCount++;
        return &instance;
    }
    return NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x * x);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x * 2);
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    void (*executeStrategy)(struct Context*, int);
} Context;

void setStrategy(Context* ctx, Strategy* strat) {
    ctx->strategy = strat;
}

void executeStrategy(Context* ctx, int x) {
    ctx->strategy->execute(x);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategy = (choice == 0) ? (Strategy){strategyA} : (Strategy){strategyB};
    Context ctx = {NULL, setStrategy, executeStrategy};
    setStrategy(&ctx, &strategy);

    int number = rand() % 100;
    executeStrategy(&ctx, number);

    Singleton* singletonInstance = getInstance();
    if (singletonInstance) {
        singletonInstance->data = number;
        printf("Singleton Data: %d\n", singletonInstance->data);
    } else {
        printf("Singleton instance already created\n");
    }

    return 0;
}