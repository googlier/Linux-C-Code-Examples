#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    Strategy strategyA = {strategyA};
    Strategy strategyB = {strategyB};

    Context context;
    setStrategy(&context, &strategyA);
    executeStrategy(&context, singleton->value);

    setStrategy(&context, &strategyB);
    executeStrategy(&context, singleton->value);

    return 0;
}