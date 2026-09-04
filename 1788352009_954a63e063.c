#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    struct Product* (*createProduct)();
} Creator;

typedef struct Product {
    void (*display)();
} Product;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->display = (void(*)())printf("Concrete Product\n");
    return product;
}

void setCreatorMethod(Creator* creator, Product* (*createProduct)()) {
    creator->createProduct = createProduct;
}

Product* createProduct(Creator* creator) {
    return creator->createProduct();
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);

    Creator creator;
    setCreatorMethod(&creator, createConcreteProduct);
    Product* product = createProduct(&creator);
    product->display();

    return 0;
}