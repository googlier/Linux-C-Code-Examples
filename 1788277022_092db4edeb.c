#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: Data = %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: Data = %d\n", data);
}

// Context Design Pattern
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
    srand(time(0));
    int choice = rand() % 2;

    struct Context context;
    if (choice == 0) {
        setStrategy(&context, strategyA);
    } else {
        setStrategy(&context, strategyB);
    }

    executeStrategy(&context, getInstance()->data);

    return 0;
}