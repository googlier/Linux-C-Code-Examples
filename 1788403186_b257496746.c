#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*create)(void);
} Product;

typedef struct {
    Product* create_product;
} Creator;

void ConcreteProductA(void) {
    printf("Product A created\n");
}

void ConcreteProductB(void) {
    printf("Product B created\n");
}

Creator* ConcreteCreatorA(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->create_product = ConcreteProductA;
    return creator;
}

Creator* ConcreteCreatorB(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->create_product = ConcreteProductB;
    return creator;
}

// Strategy pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void StrategyA(void) {
    printf("Strategy A executed\n");
}

void StrategyB(void) {
    printf("Strategy B executed\n");
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void ContextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void ContextExecuteStrategy(Context* context) {
    context->strategy->execute();
}

int main(void) {
    srand(time(NULL));

    Creator* creator = NULL;
    Context context;
    Strategy* strategy = NULL;

    int choice = rand() % 2;

    if (choice == 0) {
        creator = ConcreteCreatorA();
        strategy = StrategyA;
    } else {
        creator = ConcreteCreatorB();
        strategy = StrategyB;
    }

    creator->create_product();
    ContextSetStrategy(&context, strategy);
    ContextExecuteStrategy(&context);

    free(creator);
    return 0;
}