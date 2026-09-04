#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product\n");
    };
    return product;
}

Creator creator = {
    .factoryMethod = createConcreteProduct
};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    printf("Singleton Data: %d\n", singleton->data);

    Product* product = creator.factoryMethod();
    product->use();

    free(product);
    free(singleton);

    return 0;
}