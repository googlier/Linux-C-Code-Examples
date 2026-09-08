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
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* ConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using product\n");
    };
    return product;
}

Creator* ConcreteCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProduct;
    return creator;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    Creator* creator = ConcreteCreator();
    Product* product = creator->factoryMethod();
    product->use();

    free(singleton);
    free(creator);
    free(product);

    return 0;
}