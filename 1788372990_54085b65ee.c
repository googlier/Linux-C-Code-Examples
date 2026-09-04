#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete strategy A
void strategyAExecute() {
    printf("Executing strategy A\n");
}

// Concrete strategy B
void strategyBExecute() {
    printf("Executing strategy B\n");
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

// Set strategy
void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

// Execute strategy
void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy strategies[] = {{strategyAExecute}, {strategyBExecute}};
    int choice = rand() % 2;

    setStrategy(&context, &strategies[choice]);
    executeStrategy(&context);

    return 0;
}