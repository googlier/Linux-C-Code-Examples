#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* Singleton_getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

typedef struct {
    int value;
} Product;

Product* Product_create() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = rand() % MAX_NUM;
    return product;
}

Factory* Factory_getInstance() {
    static Factory factory = { .create = Product_create };
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = Singleton_getInstance();
    singleton->value = rand() % MAX_NUM;

    Factory* factory = Factory_getInstance();
    Product* product = factory->create();

    printf("Singleton value: %d\n", singleton->value);
    printf("Product value: %d\n", product->value);

    free(product);

    return 0;
}