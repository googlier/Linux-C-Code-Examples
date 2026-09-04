#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
void strategy1Execute(void) {
    printf("Executing strategy 1\n");
}

Strategy strategy1 = {strategy1Execute};

// Concrete strategy 2
void strategy2Execute(void) {
    printf("Executing strategy 2\n");
}

Strategy strategy2 = {strategy2Execute};

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    Context context;
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        contextSetStrategy(&context, &strategy1);
    } else {
        contextSetStrategy(&context, &strategy2);
    }

    contextExecute(&context);

    return 0;
}