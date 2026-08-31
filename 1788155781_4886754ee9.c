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
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*operation)();
} Product;

typedef struct ConcreteProductA {
    void operation() {
        printf("ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void operation() {
        printf("ConcreteProductB\n");
    }
} ConcreteProductB;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createProductA() {
    static ConcreteProductA product;
    return &product;
}

Product* createProductB() {
    static ConcreteProductB product;
    return &product;
}

Creator creatorA = {createProductA};
Creator creatorB = {createProductB};

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Strategy A\n");
}

void strategyB() {
    printf("Strategy B\n");
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Creator* creator = (rand() % 2) ? &creatorA : &creatorB;
    Product* product = creator->factoryMethod();
    product->operation();

    Strategy* strategy = (rand() % 2) ? strategyA : strategyB;
    Context context;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    return 0;
}