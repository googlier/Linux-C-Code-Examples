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
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using product\n");
    };
    return product;
}

Creator* getConcreteCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createConcreteProduct;
    return creator;
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Creator* creator = getConcreteCreator();
    Product* product = creator->factoryMethod();
    product->use();

    return 0;
}