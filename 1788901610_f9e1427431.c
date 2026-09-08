#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to manage a shared resource
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy pattern to define operations with a common interface
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

void strategyC(int value) {
    printf("Strategy C: %d / 2 = %.2f\n", value, (float)value / 2);
}

// Context to use a strategy
typedef struct {
    Strategy* strategy;
} Context;

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int value = singleton->value;

    Context context;
    int choice = rand() % 3;
    switch (choice) {
        case 0:
            context.strategy = (Strategy*)&strategyA;
            break;
        case 1:
            context.strategy = (Strategy*)&strategyB;
            break;
        case 2:
            context.strategy = (Strategy*)&strategyC;
            break;
    }

    executeStrategy(&context, value);

    return 0;
}