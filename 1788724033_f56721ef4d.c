#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    int data;
} Product;

Product* createProduct(int data) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = data;
    return product;
}

void destroyProduct(Product* product) {
    free(product);
}

// Bridge Pattern
typedef struct {
    int value;
} Implementor;

typedef struct {
    Implementor* implementor;
    void (*operation) (struct Bridge*);
} Bridge;

void bridgeOperation(Bridge* bridge) {
    bridge->implementor->value = bridge->value;
}

// Usage
int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    // Factory
    Product* product = createProduct(singleton->value);

    // Bridge
    Implementor implementor;
    implementor.value = product->data;
    Bridge bridge;
    bridge.implementor = &implementor;
    bridge.value = rand() % 100;
    bridge.operation = bridgeOperation;
    bridge.operation(&bridge);

    printf("Singleton value: %d\n", singleton->value);
    printf("Product data: %d\n", product->data);
    printf("Bridge value: %d\n", bridge.value);

    destroyProduct(product);

    return 0;
}