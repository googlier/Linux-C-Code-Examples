#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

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

// Factory Method Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createProduct() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Product is used.\n");
    };
    return product;
}

Creator* createCreator() {
    Creator *creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createProduct;
    return creator;
}

int main() {
    srand(time(NULL));
    
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Creator *creator = createCreator();
    Product *product = creator->factoryMethod();
    product->use();

    return 0;
}