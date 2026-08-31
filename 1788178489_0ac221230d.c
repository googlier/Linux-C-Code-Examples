#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_BUFFER_SIZE 100

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        instance.count = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    int value;
} Product;

typedef struct {
    Product* (*createProduct)(int);
} Factory;

Product* createProductA(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value * 2;
    return product;
}

Product* createProductB(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value * 3;
    return product;
}

Factory* getFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 1) {
        factory->createProduct = createProductA;
    } else {
        factory->createProduct = createProductB;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton buffer address: %p\n", (void*)singletonInstance);

    // Factory Pattern Usage
    int type = rand() % 2 + 1;
    Factory* factory = getFactory(type);
    Product* product = factory->createProduct(rand() % 10 + 1);
    printf("Product value: %d\n", product->value);

    // Cleanup
    free(singletonInstance);
    free(factory);
    free(product);

    return 0;
}