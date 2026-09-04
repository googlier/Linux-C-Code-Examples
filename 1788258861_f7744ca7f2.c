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
        instance->instance = NULL;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

typedef struct Factory {
    Product* (*createProduct)(int id);
} Factory;

Product* createProductA(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

Factory* createFactoryA() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = createProductA;
    return factory;
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory
    Factory* factory = createFactoryA();
    Product* product = factory->createProduct(1);
    printf("Product ID: %d\n", product->id);

    free(product);
    free(factory);

    return 0;
}