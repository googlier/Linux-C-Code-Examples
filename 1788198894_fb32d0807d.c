#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton* instances[MAX_INSTANCES];
    if (instances[INSTANCE_ID] == NULL) {
        instances[INSTANCE_ID] = (Singleton*)malloc(sizeof(Singleton));
        instances[INSTANCE_ID]->id = INSTANCE_ID;
    }
    return instances[INSTANCE_ID];
}

// Factory design pattern
typedef struct {
    int data;
} Product;

typedef struct {
    Product* (*createProduct)(int);
} Factory;

Product* createConcreteProduct(int data) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = data;
    return product;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = createConcreteProduct;
    return factory;
}

// Strategy design pattern
typedef struct {
    void (*executeStrategy)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

void setStrategy(Strategy* strategy, void (*newStrategy)(int)) {
    strategy->executeStrategy = newStrategy;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);

    Factory* factory = createFactory();
    Product* product = factory->createProduct(rand());
    printf("Product Data: %d\n", product->data);
    free(product);
    free(factory);

    Strategy strategy;
    setStrategy(&strategy, strategyA);
    strategy.executeStrategy(rand());

    setStrategy(&strategy, strategyB);
    strategy.executeStrategy(rand());

    return 0;
}