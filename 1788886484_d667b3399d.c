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

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

// Context Pattern
typedef struct {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(NULL));

    Singleton *singletonInstance = getInstance();
    singletonInstance->value = rand() % 100;

    Context context;
    Strategy strategy = {strategyA};
    setStrategy(&context, &strategy);

    printf("Singleton Value: %d\n", singletonInstance->value);
    executeStrategy(&context, singletonInstance->value);

    strategy = (Strategy){strategyB};
    setStrategy(&context, &strategy);
    executeStrategy(&context, singletonInstance->value);

    return 0;
}