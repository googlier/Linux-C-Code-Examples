#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand();
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Context using Strategy Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    struct Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Using Strategy Pattern
    Context context;
    Strategy strategyA = { strategyA };
    Strategy strategyB = { strategyB };

    setStrategy(&context, &strategyA);
    executeStrategy(&context, singleton->data);

    setStrategy(&context, &strategyB);
    executeStrategy(&context, singleton->data);

    return 0;
}