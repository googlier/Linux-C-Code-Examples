#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy) {
        context->strategy->execute(data);
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    Context context;
    setStrategy(&context, strategy);

    executeStrategy(&context, singleton->data);

    return 0;
}