#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Factory {
    Product* (*createProduct)(int);
} Factory;

Product* createProductA(int value) {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = value * 2;
    return p;
}

Product* createProductB(int value) {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = value * 3;
    return p;
}

Factory* getFactory(int type) {
    static Factory factoryA = {createProductA};
    static Factory factoryB = {createProductB};
    static Factory* factories[2] = {&factoryA, &factoryB};
    return factories[type];
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    int type = rand() % 2;
    Factory* factory = getFactory(type);
    Product* product = factory->createProduct(data);
    printf("Product Value: %d\n", product->value);

    free(product);
    free(singleton->instance);
    free(singleton);

    return 0;
}