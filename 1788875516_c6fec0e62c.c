#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int*);

void strategyA(int *data) {
    *data += 10;
}

void strategyB(int *data) {
    *data -= 5;
}

void strategyC(int *data) {
    *data *= 2;
}

typedef struct StrategyContext {
    Strategy strategy;
} StrategyContext;

void executeStrategy(StrategyContext *context, int *data) {
    context->strategy(data);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = {strategyA, strategyB, strategyC};
    int strategyIndex = rand() % 3;
    StrategyContext context = {strategies[strategyIndex]};

    int data = singleton->data;
    executeStrategy(&context, &data);
    printf("Modified Data: %d\n", data);

    return 0;
}