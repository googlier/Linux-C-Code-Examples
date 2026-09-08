#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

typedef struct Context {
    Strategy strategy;
    int value;
} Context;

void executeStrategy(Context* context) {
    context->strategy(context->value);
}

// Factory Method Pattern
typedef struct Product {
    void (*use)();
} Product;

void productAUse() {
    printf("Using Product A\n");
}

void productBUse() {
    printf("Using Product B\n");
}

Product* createProduct(int type) {
    if (type == 1) {
        Product* p = (Product*)malloc(sizeof(Product));
        p->use = productAUse;
        return p;
    } else {
        Product* p = (Product*)malloc(sizeof(Product));
        p->use = productBUse;
        return p;
    }
}

// Main
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    Context context;
    context.value = singleton->data;

    int type = rand() % 2;
    context.strategy = type == 0 ? strategyA : strategyB;

    executeStrategy(&context);

    Product* product = createProduct(type);
    product->use();

    free(product);

    return 0;
}