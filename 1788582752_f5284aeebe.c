#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        if (instance != NULL) {
            *instance = rand();
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* data) {
    *data += 10;
}

void strategyB(int* data) {
    *data -= 5;
}

void strategyC(int* data) {
    *data *= 2;
}

Strategy strategies[] = {strategyA, strategyB, strategyC};
int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

// Context Pattern Implementation
typedef struct {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, int strategyIndex) {
    if (strategyIndex >= 0 && strategyIndex < numStrategies) {
        context->strategy = &strategies[strategyIndex];
    } else {
        context->strategy = NULL;
    }
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy(&context->data);
    }
}

int main() {
    srand(time(NULL));

    Context context;
    context.data = *getInstance();
    setStrategy(&context, rand() % numStrategies);
    executeStrategy(&context);
    printf("Result: %d\n", context.data);

    freeInstance();
    return 0;
}