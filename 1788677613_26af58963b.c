#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Factory Method Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* ConcreteProductA(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void*)printf("Using ConcreteProductA\n");
    return product;
}

Product* ConcreteProductB(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void*)printf("Using ConcreteProductB\n");
    return product;
}

Creator* ConcreteCreatorA(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProductA;
    return creator;
}

Creator* ConcreteCreatorB(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProductB;
    return creator;
}

// Singleton Pattern
typedef struct Singleton {
    Creator* creator;
} Singleton;

Singleton* getInstance(void) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->creator = ConcreteCreatorA();
    }
    return instance;
}

int main(void) {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    Creator* creator = singleton->creator;
    Product* product = creator->factoryMethod();
    product->use();
    free(product);
    free(creator);
    free(singleton);
    return 0;
}