#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data doubled = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data incremented = %d\n", data + 1);
}

// Context using Strategy Pattern
typedef struct {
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
    printf("Singleton data: %d\n", singleton->data);

    Context context;
    context.data = singleton->data;

    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    return 0;
}