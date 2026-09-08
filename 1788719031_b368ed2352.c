#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*fetchData)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.fetchData = &getInstance->data;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*strategy)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy) {
        (context->strategy->strategy)();
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random data: %d\n", singleton->data);

    Context context;
    Strategy strategies[2] = { {strategyA}, {strategyB} };
    int randomStrategy = rand() % 2;

    setStrategy(&context, &strategies[randomStrategy]);
    executeStrategy(&context);

    return 0;
}