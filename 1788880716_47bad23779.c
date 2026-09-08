#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    Product base;
    void use() {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product base;
    void use() {
        printf("Using Product B\n");
    }
} ConcreteProductB;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* getFactory(int type) {
    static Factory* factoryA = NULL;
    static Factory* factoryB = NULL;
    if (type == 1) {
        if (factoryA == NULL) {
            factoryA = (Factory*)malloc(sizeof(Factory));
            factoryA->createProduct = &createProductA;
        }
        return factoryA;
    } else if (type == 2) {
        if (factoryB == NULL) {
            factoryB = (Factory*)malloc(sizeof(Factory));
            factoryB->createProduct = &createProductB;
        }
        return factoryB;
    }
    return NULL;
}

Product* createProductA() {
    ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
    product->base.use = &ConcreteProductA_use;
    return (Product*)product;
}

Product* createProductB() {
    ConcreteProductB* product = (ConcreteProductB*)malloc(sizeof(ConcreteProductB));
    product->base.use = &ConcreteProductB_use;
    return (Product*)product;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory* factory = getFactory(rand() % 2 + 1);
    Product* product = factory->createProduct();
    product->use();

    return 0;
}