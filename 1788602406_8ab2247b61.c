#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void OperationA(int value) {
    printf("Operation A: %d\n", value);
}

void OperationB(int value) {
    printf("Operation B: %d\n", value);
}

void OperationC(int value) {
    printf("Operation C: %d\n", value);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecuteStrategy(Context* context, int value) {
    context->strategy->operation(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = SingletonGetInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {OperationA}, {OperationB}, {OperationC} };
    int strategyIndex = rand() % 3;

    Context context;
    ContextSetStrategy(&context, &strategies[strategyIndex]);
    ContextExecuteStrategy(&context, singleton->value);

    return 0;
}