#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

typedef struct ProductFactory {
    Product* (*createProduct)(int id);
} ProductFactory;

Product* createProductA(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

Product* createProductB(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

ProductFactory factoryA = {createProductA};
ProductFactory factoryB = {createProductB};

int main() {
    srand(time(0));

    int patternChoice = rand() % 2;
    ProductFactory* factory;

    if (patternChoice == 0) {
        factory = &factoryA;
    } else {
        factory = &factoryB;
    }

    int productId = rand() % 100;

    Product* product = factory->createProduct(productId);

    printf("Product ID: %d\n", product->id);

    free(product);

    Singleton* singleton = getInstance(productId);

    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}