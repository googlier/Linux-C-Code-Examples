#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* concreteProduct() {
    Product *product = (Product*) malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product\n");
    };
    return product;
}

Creator* concreteCreator() {
    Creator *creator = (Creator*) malloc(sizeof(Creator));
    creator->factoryMethod = concreteProduct;
    return creator;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);

    Creator* creator = concreteCreator();
    Product* product = creator->factoryMethod();
    product->use();

    free(product);
    free(creator);

    return 0;
}