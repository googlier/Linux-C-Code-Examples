#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[2] = { {strategyA}, {strategyB} };

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Context context;
    int strategyIndex = rand() % 2;
    setStrategy(&context, strategyIndex);
    printf("Selected Strategy Index: %d\n", strategyIndex);
    executeStrategy(&context);

    return 0;
}