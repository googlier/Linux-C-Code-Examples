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
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

typedef struct Factory {
    Product* (*createProduct)(char* type);
} Factory;

Factory* getFactory(char* type) {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        if (strcmp(type, "A") == 0) {
            factory->createProduct = (Product* (*)(char*))ConcreteProductA_createProduct;
        } else if (strcmp(type, "B") == 0) {
            factory->createProduct = (Product* (*)(char*))ConcreteProductB_createProduct;
        }
    }
    return factory;
}

Product* ConcreteProductA_createProduct(char* type) {
    return (Product*)malloc(sizeof(ConcreteProductA));
}

Product* ConcreteProductB_createProduct(char* type) {
    return (Product*)malloc(sizeof(ConcreteProductB));
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Factory* factory = getFactory(choice ? "A" : "B");
    Product* product = factory->createProduct(choice ? "A" : "B");

    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    product->use();

    free(product);
    free(factory);
    free(singleton);

    return 0;
}