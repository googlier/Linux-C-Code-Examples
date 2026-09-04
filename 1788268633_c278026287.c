#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

void product1_use() {
    printf("Using Product 1\n");
}

void product2_use() {
    printf("Using Product 2\n");
}

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* getFactory(int type) {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
    }
    if (type == 1) {
        factory->createProduct = product1_use;
    } else {
        factory->createProduct = product2_use;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int type = rand() % 2 + 1;
    Factory* factory = getFactory(type);
    factory->createProduct();

    return 0;
}