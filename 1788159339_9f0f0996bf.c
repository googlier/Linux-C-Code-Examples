#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand();
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    Context context;
    Strategy strategies[] = { {strategyA}, {strategyB} };

    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    int randomStrategy = rand() % 2;
    setStrategy(&context, &strategies[randomStrategy]);
    executeStrategy(&context, singletonInstance->data);

    return 0;
}