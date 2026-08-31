#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using Product B\n");
    }
} ConcreteProductB;

Product* createProduct(int type) {
    if (type == 1) {
        return (Product*)malloc(sizeof(ConcreteProductA));
    } else {
        return (Product*)malloc(sizeof(ConcreteProductB));
    }
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    Singleton *singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    int productType = rand() % 2;
    Product *product = createProduct(productType);
    product->use();

    free(singleton);
    free(product);

    return 0;
}