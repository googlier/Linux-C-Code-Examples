#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].value = initialValue;
        count++;
        return &instances[count - 1];
    }
    return NULL;
}

// Factory Pattern
typedef struct Product {
    int id;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* getFactory(int type) {
    static Factory factories[2] = {0};
    static int count = 0;
    if (count < 2) {
        factories[count].createProduct = type == 0 ? createProductA : createProductB;
        count++;
        return &factories[count - 1];
    }
    return NULL;
}

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 1;
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 2;
    return product;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    if (singleton) {
        printf("Singleton Value: %d\n", singleton->value);
    } else {
        printf("Singleton instance limit reached.\n");
    }

    Factory* factory = getFactory(rand() % 2);
    if (factory) {
        Product* product = factory->createProduct();
        printf("Product ID: %d\n", product->id);
        free(product);
    } else {
        printf("Factory type limit reached.\n");
    }

    return 0;
}