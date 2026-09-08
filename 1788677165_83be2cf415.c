#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

void productAUse(Product* self) {
    printf("Using Product A\n");
}

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = productAUse;
    return product;
}

void productBUse(Product* self) {
    printf("Using Product B\n");
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = productBUse;
    return product;
}

// Factory Method Interface
typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

// Client Code
int main() {
    srand(time(0));
    Factory* factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    Product* product = factory->createProduct();
    product->use(product);
    return 0;
}