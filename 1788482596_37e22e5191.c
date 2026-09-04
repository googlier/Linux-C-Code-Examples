#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Strategy A: Value = %d\n", singleton->value);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Strategy B: Value = %d\n", singleton->value * 2);
}

// Context
typedef struct {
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

    Context context;
    Strategy strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < 5; i++) {
        int index = rand() % numStrategies;
        setStrategy(&context, &strategies[index]);
        executeStrategy(&context);
    }

    return 0;
}