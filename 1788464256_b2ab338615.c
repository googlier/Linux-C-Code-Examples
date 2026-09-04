#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

Strategy strategies[2] = {strategyA, strategyB};

// Context Class
typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void setStrategy(Context *context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context *context) {
    context->strategy->operation(context->data);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    singleton->data = rand() % MAX;

    Context context;
    context.data = singleton->data;
    setStrategy(&context, rand() % 2);

    executeStrategy(&context);

    return 0;
}