#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

void strategyA(struct Strategy* self) {
    printf("Executing Strategy A\n");
}

void strategyB(struct Strategy* self) {
    printf("Executing Strategy B\n");
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->strategy);
}

int main() {
    srand(time(0));

    Context context;
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;

    setStrategy(&context, strategy);
    executeStrategy(&context);

    // Change strategy
    strategy->execute = strategyB;
    executeStrategy(&context);

    free(strategy);

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}