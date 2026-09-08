#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCreated = 0;
    if (!instanceCreated) {
        instance.data = rand() % 100;
        instanceCreated = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d * 2 = %d\n", data, data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d + 5 = %d\n", data, data + 5);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->data);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[MAX_INSTANCE] = { {strategyA}, {strategyB} };
    Context context;
    context.data = singleton->data;

    for (int i = 0; i < MAX_INSTANCE; i++) {
        setStrategy(&context, &strategies[i]);
        executeStrategy(&context);
    }

    return 0;
}