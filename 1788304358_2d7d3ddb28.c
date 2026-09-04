#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data * 2 = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data + 5 = %d\n", data + 5);
}

void strategyC(int data) {
    printf("Strategy C: Data / 3 = %d\n", data / 3);
}

// Context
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
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategies[3] = {strategyA, strategyB, strategyC};
    Context context = {strategies[rand() % 3], singleton->data};

    executeStrategy(&context);

    return 0;
}