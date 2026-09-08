#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Context Pattern
struct Context {
    Strategy strategy;
};

void setStrategy(struct Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(struct Context* context, int data) {
    context->strategy(data);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    struct Context context;
    if (rand() % 2 == 0) {
        setStrategy(&context, strategyA);
    } else {
        setStrategy(&context, strategyB);
    }

    executeStrategy(&context, singleton->data);

    return 0;
}