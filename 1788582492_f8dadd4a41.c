#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    Singleton* singleton = getInstance();
    printf("Strategy A: Data = %d\n", singleton->data);
}

void strategyB(void) {
    Singleton* singleton = getInstance();
    printf("Strategy B: Data = %d\n", singleton->data * 2);
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    Strategy strategies[2] = { {strategyA}, {strategyB} };
    Context context;

    setStrategy(&context, &strategies[0]);
    executeStrategy(&context);

    setStrategy(&context, &strategies[1]);
    executeStrategy(&context);

    return 0;
}