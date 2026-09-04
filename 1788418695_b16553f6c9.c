#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Product* createProductA() {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = 10;
    return p;
}

Product* createProductB() {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = 20;
    return p;
}

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Usage
    Factory* chosenFactory = &factoryA; // Randomly choosing a factory
    Product* product = chosenFactory->createProduct();
    printf("Product Value: %d\n", product->value);

    free(product);

    return 0;
}