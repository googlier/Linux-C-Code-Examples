#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory design pattern implementation
typedef struct {
    int value;
} Product;

typedef struct {
    Product* (*createProduct)();
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = rand() % 100;
    return product;
}

void setCreator(Creator* creator, Product* (*createProduct)()) {
    creator->createProduct = createProduct;
}

Product* createProduct(Creator* creator) {
    return creator->createProduct();
}

int main() {
    srand(time(NULL));

    // Using Singleton design pattern
    Singleton* singletonInstance = getInstance();
    singletonInstance->data = 42;
    printf("Singleton data: %d\n", singletonInstance->data);

    // Using Factory design pattern
    Creator creator;
    setCreator(&creator, createConcreteProduct);
    Product* product = createProduct(&creator);
    printf("Factory product value: %d\n", product->value);

    free(product);

    return 0;
}