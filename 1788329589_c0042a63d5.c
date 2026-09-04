#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

// Factory Pattern
typedef struct {
    int value;
} Product;

typedef struct {
    Product* (*createProduct)();
} Factory;

Factory* getFactory() {
    static Factory factory;
    factory.createProduct = NULL;
    return &factory;
}

void setFactoryCreateProduct(Factory* factory, Product* (*createProduct)()) {
    factory->createProduct = createProduct;
}

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = 10;
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = 20;
    return product;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    setSingletonData(rand() % 100);
    printf("Singleton Data: %d\n", getSingletonData());

    // Factory Pattern
    Factory* factory = getFactory();
    if (rand() % 2 == 0) {
        setFactoryCreateProduct(factory, createProductA);
    } else {
        setFactoryCreateProduct(factory, createProductB);
    }
    Product* product = factory->createProduct();
    printf("Product Value: %d\n", product->value);

    // Strategy Pattern
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (rand() % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    strategy->execute();

    return 0;
}