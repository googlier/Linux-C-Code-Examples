#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Product;

typedef struct {
    Product* (*createProduct)();
} Creator;

void ConcreteProductA() {
    printf("Product A created\n");
}

void ConcreteProductB() {
    printf("Product B created\n");
}

Product* ConcreteCreatorA() {
    static Product product;
    product.create = ConcreteProductA;
    return &product;
}

Product* ConcreteCreatorB() {
    static Product product;
    product.create = ConcreteProductB;
    return &product;
}

Creator* ConcreteCreatorAFactory() {
    static Creator creator;
    creator.createProduct = ConcreteCreatorA;
    return &creator;
}

Creator* ConcreteCreatorBFactory() {
    static Creator creator;
    creator.createProduct = ConcreteCreatorB;
    return &creator;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Creator* creator;
    if (choice == 0) {
        creator = ConcreteCreatorAFactory();
    } else {
        creator = ConcreteCreatorBFactory();
    }

    Product* product = creator->createProduct();
    product->create();

    return 0;
}