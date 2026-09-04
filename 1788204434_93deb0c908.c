#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int data;
} Product;

typedef struct {
    Product* (*createProduct)();
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = rand() % 100;
    return product;
}

Creator* createCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = createConcreteProduct;
    return creator;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    Creator* creator = createCreator();
    Product* product = creator->createProduct();
    printf("Product Data: %d\n", product->data);

    free(product);
    free(creator);

    return 0;
}