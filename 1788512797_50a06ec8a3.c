#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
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

typedef struct ConcreteProductA {
    void use() {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* getFactory(char type) {
    static Factory factoryA = { (Product*)malloc(sizeof(ConcreteProductA)) };
    static Factory factoryB = { (Product*)malloc(sizeof(ConcreteProductB)) };
    if (type == 'A') {
        return &factoryA;
    } else if (type == 'B') {
        return &factoryB;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    char type = rand() % 2 == 0 ? 'A' : 'B';
    Factory* factory = getFactory(type);
    if (factory != NULL) {
        Product* product = factory->createProduct;
        product->use();
    }

    return 0;
}