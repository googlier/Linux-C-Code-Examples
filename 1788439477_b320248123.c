#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data doubled = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data squared = %d\n", data * data);
}

void strategyC(int data) {
    printf("Strategy C: Data incremented = %d\n", data + 1);
}

// Context Pattern Implementation
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategies[] = {strategyA, strategyB, strategyC};
    int randomStrategy = rand() % 3;

    Context context = {strategies[randomStrategy], singleton->data};
    executeStrategy(&context);

    return 0;
}