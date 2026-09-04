#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int getValue(void* instance) {
    return ((Singleton*)instance)->data;
}

// Strategy Design Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int a;
    int b;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int execute(Context* context) {
    return context->strategy->operation(context->a, context->b);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", getValue(singleton));

    Strategy strategies[] = { {add}, {subtract} };
    int strategyIndex = rand() % 2;

    Context context;
    context.a = rand() % 100;
    context.b = rand() % 100;
    setStrategy(&context, &strategies[strategyIndex]);

    int result = execute(&context);
    printf("Operation result: %d\n", result);

    return 0;
}