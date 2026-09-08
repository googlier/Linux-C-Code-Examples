#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*createProduct)(void);
} Creator;

Product* ConcreteProductA(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void(*)())printf;
    return product;
}

Product* ConcreteProductB(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void(*)())puts;
    return product;
}

Creator* ConcreteCreatorA(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = ConcreteProductA;
    return creator;
}

Creator* ConcreteCreatorB(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = ConcreteProductB;
    return creator;
}

// Client Code
int main() {
    srand(time(NULL));
    Creator* creator = rand() % 2 ? ConcreteCreatorA() : ConcreteCreatorB();
    Product* product = creator->createProduct();
    product->use("Hello World");
    free(product);
    free(creator);
    return 0;
}