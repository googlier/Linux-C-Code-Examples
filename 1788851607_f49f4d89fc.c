#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->instance_count = 0;
    } else {
        instance->instance_count++;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Creator* getCreator(int type) {
    static Creator* creator = NULL;
    if (creator == NULL) {
        creator = (Creator*)malloc(sizeof(Creator));
    }
    switch (type) {
        case 1:
            creator->createProduct = createProductA;
            break;
        case 2:
            creator->createProduct = createProductB;
            break;
        default:
            creator->createProduct = NULL;
            break;
    }
    return creator;
}

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 1;
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 2;
    return product;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    int creator_type = rand() % 2 + 1;
    Creator* creator = getCreator(creator_type);
    Product* product = creator->createProduct();

    printf("Singleton Value: %d\n", singleton->value);
    printf("Product ID: %d\n", product->id);

    free(product);

    return 0;
}