#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].value = val;
        count++;
    }
    return &instances[0];
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int val) {
    printf("Operation A: %d\n", val);
}

void operationB(int val) {
    printf("Operation B: %d\n", val);
}

Strategy strategies[] = { {operationA}, {operationB} };

// Factory Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

Context* createContext(int type) {
    Context* context = (Context*)malloc(sizeof(Context));
    if (type == 0) {
        context->strategy = &strategies[0];
    } else {
        context->strategy = &strategies[1];
    }
    return context;
}

void executeStrategy(Context* context, int val) {
    context->strategy->operation(val);
}

int main() {
    srand(time(NULL));

    int randomVal = rand() % 100;

    Singleton* singletonInstance = getInstance(randomVal);
    printf("Singleton Value: %d\n", singletonInstance->value);

    int strategyType = rand() % 2;
    Context* context = createContext(strategyType);
    executeStrategy(context, randomVal);

    free(context);

    return 0;
}