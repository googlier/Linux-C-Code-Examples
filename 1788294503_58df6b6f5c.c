#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy Strategy;
typedef int (*StrategyFunc)(int, int);

typedef struct {
    StrategyFunc strategy;
} Context;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Context* context, StrategyFunc strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy(a, b);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Context context;
    setStrategy(&context, add);
    printf("Addition Result: %d\n", executeStrategy(&context, 10, 20));

    setStrategy(&context, subtract);
    printf("Subtraction Result: %d\n", executeStrategy(&context, 10, 20));

    free(singleton);

    return 0;
}