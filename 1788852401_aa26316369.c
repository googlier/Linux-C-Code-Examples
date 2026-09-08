#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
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
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 0) {
        factory->createProduct = (Product* (*)()) &createProductA;
    } else {
        factory->createProduct = (Product* (*)()) &createProductB;
    }
    return factory;
}

Product* createProductA() {
    return (Product*)malloc(sizeof(ConcreteProductA));
}

Product* createProductB() {
    return (Product*)malloc(sizeof(ConcreteProductB));
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Usage
    int type = rand() % 2;
    Factory* factory = getFactory(type);
    Product* product = factory->createProduct();
    product->use();

    return 0;
}