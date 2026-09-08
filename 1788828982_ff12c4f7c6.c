#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*fetchData)(void);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->fetchData = fetchData;
    }
    return instance;
}

int fetchData() {
    static int count = 0;
    return ++count;
}

// Factory Pattern
typedef struct {
    void (*operation)(void);
} Product;

typedef struct {
    Product* (*createProduct)(void);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = createProduct;
    return factory;
}

Product* createProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->operation = operation;
    return product;
}

void operation() {
    Singleton* singleton = getInstance();
    printf("Fetched data: %d\n", singleton->fetchData());
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    Product* product = factory->createProduct();
    product->operation();
    free(product);
    free(factory);
    return 0;
}