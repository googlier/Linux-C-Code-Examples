#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    int type;
} Product;

typedef struct ProductFactory {
    Product* (*createProduct)(int type);
} ProductFactory;

Product* createConcreteProductA(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    return product;
}

Product* createConcreteProductB(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    return product;
}

void registerProductFactory(ProductFactory* factory, int type, Product* (*createProduct)(int)) {
    factory->createProduct = createProduct;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    ProductFactory factory;
    registerProductFactory(&factory, 1, createConcreteProductA);
    registerProductFactory(&factory, 2, createConcreteProductB);

    Product* productA = factory.createProduct(1);
    Product* productB = factory.createProduct(2);

    printf("Product A Type: %d\n", productA->type);
    printf("Product B Type: %d\n", productB->type);

    free(productA);
    free(productB);

    return 0;
}