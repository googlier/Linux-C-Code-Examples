#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Product* createProductA() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->value = rand() % 100;
    return product;
}

Factory factoryA = {createProductA};

Product* createProductB() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->value = rand() % 100 + 100;
    return product;
}

Factory factoryB = {createProductB};

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 50);
}

// Context Design Pattern
typedef struct Context {
    Strategy strategy;
    int value;
} Context;

void executeStrategy(Context *context) {
    context->strategy(context->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    Product* product = factory->createProduct();
    printf("Product Value: %d\n", product->value);
    free(product);

    Context context = {strategyA, rand() % 100};
    executeStrategy(&context);

    context.strategy = strategyB;
    executeStrategy(&context);

    return 0;
}