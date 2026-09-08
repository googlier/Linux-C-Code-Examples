#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    Singleton* (*factoryMethod)();
} Creator;

Creator* createCreator(Singleton* (*factoryMethod)()) {
    Creator *creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = factoryMethod;
    return creator;
}

// Product Interface
typedef struct Product {
    void (*use)();
} Product;

// Concrete Product
typedef struct ConcreteProduct {
    Product product;
    int value;
} ConcreteProduct;

void useProduct(Product *product) {
    ConcreteProduct *concreteProduct = (ConcreteProduct*)product;
    printf("Using product with value: %d\n", concreteProduct->value);
}

// Concrete Creator
Product* createProduct() {
    ConcreteProduct *product = (ConcreteProduct*)malloc(sizeof(ConcreteProduct));
    product->product.use = useProduct;
    product->value = getInstance()->value;
    return (Product*)product;
}

int main() {
    srand(time(NULL));

    Creator *creator = createCreator(createProduct);

    Product *product = creator->factoryMethod();

    product->use();

    free(product);
    free(creator);

    return 0;
}