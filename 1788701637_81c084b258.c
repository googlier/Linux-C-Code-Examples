#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProduct {
    Product base;
    void use(Product* p) {
        printf("Using Concrete Product\n");
    }
} ConcreteProduct;

Product* createProduct() {
    return (Product*)malloc(sizeof(ConcreteProduct));
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

typedef struct ConcreteStrategy {
    Strategy base;
    void execute(Strategy* s) {
        printf("Executing Concrete Strategy\n");
    }
} ConcreteStrategy;

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    void setStrategy(Strategy* s) {
        strategy = s;
    }
    void executeStrategy(Context* c) {
        c->strategy->execute(c->strategy);
    }
} Context;

int main() {
    // Singleton Example
    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Example
    Product* product = createProduct();
    product->use(product);
    free(product);

    // Strategy Example
    Strategy* strategy = (Strategy*)malloc(sizeof(ConcreteStrategy));
    Context* context = (Context*)malloc(sizeof(Context));
    context->setStrategy(strategy);
    context->executeStrategy(context);
    free(strategy);
    free(context);

    return 0;
}