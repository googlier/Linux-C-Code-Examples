#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int a) {
    return a + 10;
}

int strategyB(int a) {
    return a * 2;
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context *context, int a) {
    return context->strategy->execute(a);
}

int main() {
    srand(time(NULL));

    Singleton *singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    if (rand() % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    Context *context = (Context*) malloc(sizeof(Context));
    setStrategy(context, strategy);

    int input = rand() % 100;
    printf("Input Value: %d\n", input);
    printf("Result of Strategy Execution: %d\n", executeStrategy(context, input));

    free(singletonInstance);
    free(strategy);
    free(context);

    return 0;
}