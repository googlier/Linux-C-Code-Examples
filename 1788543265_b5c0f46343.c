#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
    struct Singleton* (*getInstance)();
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->getInstance = getInstance;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) {
        return a / b;
    }
    return -1; // Error handling for division by zero
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    int (*executeStrategy)(struct Context*, int, int);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context* context, int a, int b) {
    return context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int operation = rand() % 4;
    switch (operation) {
        case 0:
            strategy->execute = add;
            break;
        case 1:
            strategy->execute = subtract;
            break;
        case 2:
            strategy->execute = multiply;
            break;
        case 3:
            strategy->execute = divide;
            break;
    }

    Context* context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);
    int a = rand() % 100;
    int b = rand() % 100;
    printf("Operation result: %d\n", executeStrategy(context, a, b));

    destroyInstance();
    free(strategy);
    free(context);

    return 0;
}