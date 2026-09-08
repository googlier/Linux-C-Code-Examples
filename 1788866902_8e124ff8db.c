#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].value = value;
        instanceCount++;
        return &instances[instanceCount - 1];
    }
    
    return NULL;
}

// Factory Pattern Implementation
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* concreteProduct1() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using Concrete Product 1\n");
    };
    return product;
}

Product* concreteProduct2() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using Concrete Product 2\n");
    };
    return product;
}

Creator* concreteCreator1() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = concreteProduct1;
    return creator;
}

Creator* concreteCreator2() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = concreteProduct2;
    return creator;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    if (singleton) {
        printf("Singleton Value: %d\n", singleton->value);
    } else {
        printf("Cannot create more than one instance\n");
    }

    Creator* creator = (rand() % 2 == 0) ? concreteCreator1() : concreteCreator2();
    Product* product = creator->factoryMethod();
    product->use();

    return 0;
}