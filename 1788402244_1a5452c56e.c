#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = rand() % 1000;
    return product;
}

Factory factory = {
    .createProduct = createConcreteProduct
};

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Product* product = factory.createProduct();
    printf("Product ID: %d\n", product->id);

    free(product);
    free(singletonInstance);

    return 0;
}