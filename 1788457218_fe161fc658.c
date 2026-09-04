#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x);
}

void strategyC(int x) {
    printf("Strategy C: %d\n", x);
}

Strategy strategies[] = {strategyA, strategyB, strategyC};

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int index) {
    context->strategy = &strategies[index];
}

void executeStrategy(Context* context, int x) {
    context->strategy->execute(x);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Context context;
    int strategyIndex = rand() % 3;
    setStrategy(&context, strategyIndex);
    executeStrategy(&context, singleton->data);

    return 0;
}