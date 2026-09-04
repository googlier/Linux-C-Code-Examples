#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int created = 0;
    if (created < MAX_INSTANCES) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        created++;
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

typedef struct Factory {
    Product *(*createProduct)();
} Factory;

Factory* getFactory(int choice) {
    Factory *factory = (Factory *)malloc(sizeof(Factory));
    switch (choice) {
        case 1:
            factory->createProduct = &createProductA;
            break;
        case 2:
            factory->createProduct = &createProductB;
            break;
        default:
            factory->createProduct = NULL;
            break;
    }
    return factory;
}

Product* createProductA() {
    return (Product *)malloc(sizeof(ProductA));
}

Product* createProductB() {
    return (Product *)malloc(sizeof(ProductB));
}

int main() {
    srand(time(NULL));
    
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory *factory = getFactory(rand() % 2 + 1);
    Product *product = factory->createProduct();
    product->use();

    free(product);
    free(factory);
    free(singleton);

    return 0;
}