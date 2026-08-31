```c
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
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ProductA {
    void use() {
        printf("Using Product A\n");
    }
} ProductA;

typedef struct ProductB {
    void use() {
        printf("Using Product B\n");
    }
} ProductB;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

typedef struct ConcreteCreatorA {
    Product* createProduct() {
        Product* product = (Product*)malloc(sizeof(ProductA));
        product->use = ProductA_use;
        return product;
    }
} ConcreteCreatorA;

typedef struct ConcreteCreatorB {
    Product* createProduct() {
        Product* product = (Product*)malloc(sizeof(ProductB));
        product->use = ProductB_use;
        return product;
    }
} ConcreteCreatorB;

int main() {
    srand(time(NULL));
    Creator* creator = (rand() % 2 == 0) ? (Creator*)malloc(sizeof(ConcreteCreatorA)) : (Creator*)malloc(sizeof(ConcreteCreatorB));

    Product* product = creator->createProduct();
    product->use();

    free(product);
    free(creator);

    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}
```