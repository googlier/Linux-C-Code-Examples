#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Factory {
    Product* (*createProduct)(void);
} Factory;

Product* createProductA(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void(*)())printf;
    return product;
}

Factory* createFactoryA(void) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = createProductA;
    return factory;
}

Product* createProductB(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void(*)())puts;
    return product;
}

Factory* createFactoryB(void) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = createProductB;
    return factory;
}

int main(void) {
    srand(time(NULL));
    Factory* factory;
    Product* product;

    if (rand() % 2 == 0) {
        factory = createFactoryA();
    } else {
        factory = createFactoryB();
    }

    product = factory->createProduct();
    product->use("Hello, World!");

    free(product);
    free(factory);

    return 0;
}