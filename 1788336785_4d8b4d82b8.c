#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % MAX;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* getProductFactory(int type) {
    static Factory factory;
    if (type == 1) {
        factory.createProduct = (Product* (*)())malloc(sizeof(Product));
        (*factory.createProduct)->value = rand() % MAX;
    }
    return &factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    Factory* factory = getProductFactory(1);
    Product* product = factory->createProduct();
    printf("Factory Product Value: %d\n", product->value);

    free(product);

    return 0;
}