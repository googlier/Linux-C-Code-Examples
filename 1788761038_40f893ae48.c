#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    int id;
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* createProductA() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->id = 1;
    return product;
}

Product* createProductB() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->id = 2;
    return product;
}

Creator creators[2] = {
    {createProductA},
    {createProductB}
};

// Problem: Implement a function to randomly create a product using the Factory Pattern and return its ID
int getRandomProductID() {
    srand(time(0));
    int index = rand() % 2;
    Product *product = creators[index].createProduct();
    int id = product->id;
    free(product);
    return id;
}

int main() {
    int id = getRandomProductID();
    printf("Random Product ID: %d\n", id);
    return 0;
}