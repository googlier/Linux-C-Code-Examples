#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*useProduct)();
} Product;

void useProduct1() {
    printf("Product 1 used\n");
}

void useProduct2() {
    printf("Product 2 used\n");
}

Product* createProduct(int type) {
    if (type == 1) {
        Product *product = (Product*) malloc(sizeof(Product));
        product->useProduct = useProduct1;
        return product;
    } else {
        Product *product = (Product*) malloc(sizeof(Product));
        product->useProduct = useProduct2;
        return product;
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton *singleton1 = getInstance(10);
    Singleton *singleton2 = getInstance(20);
    printf("Singleton Data: %d\n", singleton1->data);

    // Factory Pattern Usage
    Product *product = createProduct(rand() % 2 + 1);
    product->useProduct();

    return 0;
}