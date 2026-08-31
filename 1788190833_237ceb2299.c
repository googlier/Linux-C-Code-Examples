#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*getValue)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {42, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = &getValue;
    }
    return &instance;
}

int getValue(Singleton* instance) {
    return instance->data;
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", getValue(singleton));

    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};

    Context context;
    setStrategy(&context, &addStrategy);
    printf("Addition result: %d\n", executeStrategy(&context, 5, 3));

    setStrategy(&context, &subtractStrategy);
    printf("Subtraction result: %d\n", executeStrategy(&context, 5, 3));

    return 0;
}