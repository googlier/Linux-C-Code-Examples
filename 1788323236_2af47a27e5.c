#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getSingletonInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*useProduct)();
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* createConcreteProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->useProduct = () => printf("Using Product A\n");
    return product;
}

Product* createConcreteProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->useProduct = () => printf("Using Product B\n");
    return product;
}

Creator* createCreatorA() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = createConcreteProductA;
    return creator;
}

Creator* createCreatorB() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = createConcreteProductB;
    return creator;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Creator* creator;
    if (choice == 0) {
        creator = createCreatorA();
    } else {
        creator = createCreatorB();
    }
    Product* product = creator->createProduct();
    product->useProduct();
    free(product);
    free(creator);
    free(getSingletonInstance(0));
    return 0;
}