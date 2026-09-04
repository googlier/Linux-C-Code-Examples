#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Pattern
typedef struct Product {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

typedef struct Factory {
    Product* (*createProduct)(int);
} Factory;

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createProduct = createProduct;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Factory* factory = getFactory();
    Product* product1 = factory->createProduct(1);
    Product* product2 = factory->createProduct(2);
    printf("Product 1 ID: %d\n", product1->id);
    printf("Product 2 ID: %d\n", product2->id);

    free(singleton);
    free(product1);
    free(product2);
    free(factory);

    return 0;
}