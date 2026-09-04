#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
    struct Singleton *next;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*) malloc(sizeof(Singleton));
        instance[0]->value = value;
        instance[0]->next = NULL;
    }
    return instance[0];
}

// Factory Method Design Pattern
typedef struct Product {
    int type;
    void (*operation)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createProduct1() {
    Product* product = (Product*) malloc(sizeof(Product));
    product->type = 1;
    product->operation = []() { printf("Product 1 Operation\n"); };
    return product;
}

Product* createProduct2() {
    Product* product = (Product*) malloc(sizeof(Product));
    product->type = 2;
    product->operation = []() { printf("Product 2 Operation\n"); };
    return product;
}

Creator* getCreator(char type) {
    static Creator* creators[3] = {NULL, NULL, NULL};
    if (creators[type] == NULL) {
        if (type == '1') {
            creators[type] = (Creator*) malloc(sizeof(Creator));
            creators[type]->factoryMethod = createProduct1;
        } else if (type == '2') {
            creators[type] = (Creator*) malloc(sizeof(Creator));
            creators[type]->factoryMethod = createProduct2;
        }
    }
    return creators[type];
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    char type = rand() % 2 + '1';
    Creator* creator = getCreator(type);
    Product* product = creator->factoryMethod();
    product->operation();

    return 0;
}