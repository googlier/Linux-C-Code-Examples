#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    Strategy *strategy = (choice == 0) ? (Strategy*) strategyA : (Strategy*) strategyB;

    Context context;
    setStrategy(&context, strategy);

    int value = rand() % 100;
    executeStrategy(&context, value);

    Singleton *singleton = getInstance(value);
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}