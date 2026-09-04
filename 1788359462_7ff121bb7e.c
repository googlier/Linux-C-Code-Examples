#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int data) {
    printf("Operation A: %d\n", data);
}

void operationB(int data) {
    printf("Operation B: %d\n", data);
}

Strategy strategies[] = { {operationA}, {operationB} };

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void executeStrategy(Context* context) {
    context->strategy->operation(10);
}

int main() {
    srand(time(0));

    int data = rand() % 100;
    Singleton* singleton = getInstance(data);

    int strategyIndex = rand() % 2;
    Context context = { &strategies[strategyIndex] };

    executeStrategy(&context);

    return 0;
}