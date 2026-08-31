#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product\n");
    };
    return product;
}

Creator creator = {
    .createProduct = createConcreteProduct
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        // Singleton Pattern Usage
        Singleton* singleton = getInstance();
        singleton->data = 42;
        printf("Singleton Data: %d\n", singleton->data);
    } else {
        // Factory Pattern Usage
        Product* product = creator.createProduct();
        product->use();
        free(product);
    }

    return 0;
}