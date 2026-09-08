#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Product* createProductA() {
    Product* product = (Product*) malloc(sizeof(Product));
    product->value = rand() % MAX;
    return product;
}

Factory factoryA = {createProductA};

// Usage
int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Product* product = factoryA.createProduct();
    printf("Product Value: %d\n", product->value);

    free(product);

    return 0;
}