#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct Product {
    int id;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Product* createConcreteProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 1;
    return product;
}

Product* createConcreteProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 2;
    return product;
}

Factory factoryA = { createConcreteProductA };
Factory factoryB = { createConcreteProductB };

// Singleton pattern
Factory* getFactory() {
    static Factory* instance = NULL;
    if (instance == NULL) {
        srand(time(NULL));
        int choice = rand() % 2;
        if (choice == 0) {
            instance = &factoryA;
        } else {
            instance = &factoryB;
        }
    }
    return instance;
}

int main() {
    Factory* factory = getFactory();
    Product* product = factory->createProduct();
    printf("Product ID: %d\n", product->id);
    free(product);
    return 0;
}