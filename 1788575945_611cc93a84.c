#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + x);
}

// Context Class
typedef struct {
    Strategy* strategy;
    void (*setStrategy)(Strategy*);
    void (*executeStrategy)(int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int x) {
    context->strategy->execute(x);
}

int main() {
    srand(time(NULL));

    Context context;
    context.executeStrategy = executeStrategy;

    Strategy* strategy = (rand() % 2) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    setStrategy(&context, strategy);

    int x = rand() % 10;
    context.executeStrategy(&context, x);

    return 0;
}