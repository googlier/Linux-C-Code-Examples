#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    free(instance);
    instance = NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*doOperation)(int, int);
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
    if(b != 0) return a / b;
    return -1;
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    int num1;
    int num2;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    printf("Result: %d\n", context->strategy->doOperation(context->num1, context->num2));
}

int main() {
    srand(time(0));

    Context* context = (Context*)malloc(sizeof(Context));
    context->num1 = rand() % 100;
    context->num2 = rand() % 100;

    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};
    Strategy multiplyStrategy = {multiply};
    Strategy divideStrategy = {divide};

    setStrategy(context, &addStrategy);
    executeStrategy(context);

    setStrategy(context, &subtractStrategy);
    executeStrategy(context);

    setStrategy(context, &multiplyStrategy);
    executeStrategy(context);

    setStrategy(context, &divideStrategy);
    executeStrategy(context);

    destroyInstance();
    free(context);

    return 0;
}