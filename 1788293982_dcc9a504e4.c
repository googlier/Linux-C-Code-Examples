#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Strategy A: Value = %d\n", singleton->value);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Strategy B: Value = %d\n", singleton->value * 2);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Context context;
    setStrategy(&context, &strategies[rand() % 2]);

    executeStrategy(&context);

    return 0;
}