#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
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

typedef struct ConcreteProduct {
    void (*use)();
} ConcreteProduct;

void useProduct(Product *product) {
    product->use();
}

Product* createProduct(int type) {
    if (type == 1) {
        Product *product = (Product*)malloc(sizeof(Product));
        product->use = (void*)useProduct;
        return product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Example
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Example
    Product *product = createProduct(1);
    useProduct(product);

    free(singleton);
    free(product);

    return 0;
}