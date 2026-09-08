#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern

typedef struct {
    void (*create)(void);
} Product;

typedef struct {
    Product* (*getProduct)(void);
} Factory;

void ProductA(void) {
    printf("Creating Product A\n");
}

Product* FactoryA getProduct(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->create = ProductA;
    return product;
}

void ProductB(void) {
    printf("Creating Product B\n");
}

Product* FactoryB getProduct(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->create = ProductB;
    return product;
}

Factory* getFactory(int type) {
    if (type == 1) {
        static Factory factoryA = {FactoryA getProduct};
        return &factoryA;
    } else {
        static Factory factoryB = {FactoryB getProduct};
        return &factoryB;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    Factory* factory = getFactory(type);
    Product* product = factory->getProduct();
    product->create();
    free(product);
    return 0;
}