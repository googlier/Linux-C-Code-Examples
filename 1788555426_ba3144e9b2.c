#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method

// Product
typedef struct {
    int number;
} Product;

// Creator
typedef struct {
    Product* (*createProduct)();
} Creator;

// Concrete Product
Product* createConcreteProduct() {
    Product* p = (Product*)malloc(sizeof(Product));
    p->number = rand() % 100;
    return p;
}

// Concrete Creator
Creator creator = {createConcreteProduct};

int main() {
    srand(time(0));
    Product* product = creator.createProduct();
    printf("Generated number: %d\n", product->number);
    free(product);
    return 0;
}