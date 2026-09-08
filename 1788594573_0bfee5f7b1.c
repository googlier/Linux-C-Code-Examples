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
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
    char name[50];
} Product;

typedef struct Factory {
    Product* (*createProduct)(int id, const char* name);
} Factory;

Product* createProductImpl(int id, const char* name) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    snprintf(product->name, 50, "%s", name);
    return product;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = createProductImpl;
    return factory;
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    // Create Factory and Product
    Factory* factory = createFactory();
    Product* product = factory->createProduct(rand() % 1000, "Random Product");

    printf("Singleton Data: %d\n", singleton->data);
    printf("Product ID: %d, Name: %s\n", product->id, product->name);

    // Clean up
    free(product);
    free(factory->createProduct);
    free(factory);

    return 0;
}