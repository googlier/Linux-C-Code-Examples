#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

// Context that uses a strategy
typedef struct {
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
    srand(time(NULL));

    // Singleton instance
    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy context
    Context context;
    context.data = singletonInstance->data;

    // Choose a random strategy
    int strategyChoice = rand() % 2;
    if (strategyChoice == 0) {
        setStrategy(&context, (Strategy*)&strategyA);
    } else {
        setStrategy(&context, (Strategy*)&strategyB);
    }

    // Execute chosen strategy
    executeStrategy(&context);

    return 0;
}