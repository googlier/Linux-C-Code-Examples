#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }

    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int, int);

void strategyA(int a, int b) {
    printf("Strategy A: %d + %d = %d\n", a, b, a + b);
}

void strategyB(int a, int b) {
    printf("Strategy B: %d * %d = %d\n", a, b, a * b);
}

// Context using Strategy
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int a, int b) {
    if (context->strategy != NULL) {
        context->strategy(a, b);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Context context;
    setStrategy(&context, strategyA);
    executeStrategy(&context, 5, 3);

    setStrategy(&context, strategyB);
    executeStrategy(&context, 5, 3);

    return 0;
}