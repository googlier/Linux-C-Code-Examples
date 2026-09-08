#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].data = rand() % 100;
        count++;
    }
    return &instance[0];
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

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy1Obj = {strategy1};
    Strategy strategy2Obj = {strategy2};

    Context context;

    setStrategy(&context, &strategy1Obj);
    executeStrategy(&context, singleton->data);

    setStrategy(&context, &strategy2Obj);
    executeStrategy(&context, singleton->data);

    return 0;
}