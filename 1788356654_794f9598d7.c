#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*create)();
} Creator;

Product* createProductA() {
    Product* product = malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product A\n");
    };
    return product;
}

Product* createProductB() {
    Product* product = malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product B\n");
    };
    return product;
}

Creator* getCreatorA() {
    static Creator creator;
    creator.create = createProductA;
    return &creator;
}

Creator* getCreatorB() {
    static Creator creator;
    creator.create = createProductB;
    return &creator;
}

int main() {
    srand(time(0));
    int decision = rand() % 2;
    Creator* creator = decision ? getCreatorA() : getCreatorB();
    Product* product = creator->create();
    product->use();
    free(product);
    return 0;
}