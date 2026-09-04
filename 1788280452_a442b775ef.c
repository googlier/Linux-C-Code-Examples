#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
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

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 1) {
        factory->createProduct = (Product* (*)())ConcreteProductA;
    } else {
        factory->createProduct = (Product* (*)())ConcreteProductB;
    }
    return factory;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton value: %d\n", singleton->value);

    // Factory Pattern Usage
    int type = rand() % 2 + 1;
    Factory* factory = createFactory(type);
    Product* product = factory->createProduct();
    product->use();

    free(singleton);
    free(factory);

    return 0;
}