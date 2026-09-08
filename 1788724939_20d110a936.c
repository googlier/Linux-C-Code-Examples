#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

typedef struct {
    int data;
} Product;

Product* createProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = rand() % 100;
    return product;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createProduct;
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = 42;

    // Factory Pattern Usage
    Factory* factory = createFactory();
    Product* product = factory->create();
    printf("Random Value: %d\n", product->data);

    free(product);
    free(factory);

    return 0;
}