#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*createProduct)(void);
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    if (product == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    product->use = []() { printf("Using concrete product\n"); };
    return product;
}

Creator* createCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    if (creator == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    creator->createProduct = createConcreteProduct;
    return creator;
}

int main() {
    srand(time(NULL));

    Creator* creator = createCreator();
    Product* product = creator->createProduct();

    product->use();

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton data: %d\n", singleton->data);

    free(product);
    free(creator);
    free(singleton->instance);
    free(singleton);

    return 0;
}