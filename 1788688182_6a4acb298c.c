#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using Product B\n");
    }
} ConcreteProductB;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* getFactory(int type) {
    static Factory factoryA = { createProductA };
    static Factory factoryB = { createProductB };
    if (type == 0) return &factoryA;
    else return &factoryB;
}

Product* createProductA() {
    return (Product*) malloc(sizeof(ConcreteProductA));
}

Product* createProductB() {
    return (Product*) malloc(sizeof(ConcreteProductB));
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Factory* factory = getFactory(rand() % 2);
    Product* product = factory->createProduct();
    product->use();

    return 0;
}