#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1(void) {
    printf("Executing Strategy 1\n");
}

void strategy2(void) {
    printf("Executing Strategy 2\n");
}

Strategy* createStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = strategy1;
    } else {
        strategy->execute = strategy2;
    }
    return strategy;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;

    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = createStrategy(choice);

    executeStrategy(context);

    free(context->strategy);
    free(context);

    return 0;
}