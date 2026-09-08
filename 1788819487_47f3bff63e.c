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
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Creator *getCreator() {
    static Creator *creator = NULL;
    if (creator == NULL) {
        creator = (Creator *)malloc(sizeof(Creator));
        creator->createProduct = getInstance;
    }
    return creator;
}

int main() {
    srand(time(0));
    Creator *creator = getCreator();
    Product *product = creator->createProduct();
    printf("Random data from Singleton: %d\n", product->value);
    free(product);
    free(creator);
    return 0;
}