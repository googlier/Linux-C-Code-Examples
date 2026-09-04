#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data + 10);
}

void strategy3(int data) {
    printf("Strategy 3: %d\n", data / 2);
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
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int strategyIndex = rand() % 3;

    Context context;
    context.data = singleton->data;
    setStrategy(&context, &strategies[strategyIndex]);
    executeStrategy(&context);

    return 0;
}