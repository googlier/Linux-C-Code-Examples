#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data multiplied by 2 = %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: Data divided by 2 = %d\n", data / 2);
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
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    Strategy strategies[2] = { { strategy1 }, { strategy2 } };

    Context context;
    context.data = singleton->data;

    setStrategy(&context, strategies[rand() % 2]);
    executeStrategy(&context);

    return 0;
}