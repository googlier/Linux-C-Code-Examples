#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num * 3);
}

// Context
typedef struct {
    Strategy* strategy;
    int data;
} Context;

void executeStrategy(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[2] = {strategyA, strategyB};
    Context context;

    for (int i = 0; i < 5; i++) {
        context.data = rand() % 100;
        context.strategy = &strategies[rand() % 2];
        executeStrategy(&context);
    }

    return 0;
}