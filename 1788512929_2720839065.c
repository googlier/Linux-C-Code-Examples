#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProduct1 {
    void use() {
        printf("Using ConcreteProduct1\n");
    }
} ConcreteProduct1;

typedef struct ConcreteProduct2 {
    void use() {
        printf("Using ConcreteProduct2\n");
    }
} ConcreteProduct2;

Product* createProduct(char *productType) {
    if (strcmp(productType, "ConcreteProduct1") == 0) {
        return (Product*)malloc(sizeof(ConcreteProduct1));
    } else if (strcmp(productType, "ConcreteProduct2") == 0) {
        return (Product*)malloc(sizeof(ConcreteProduct2));
    }
    return NULL;
}

// Bridge Design Pattern
typedef struct Implementor {
    void operationImpl();
} Implementor;

typedef struct ConcreteImplementorA {
    void operationImpl() {
        printf("ConcreteImplementorA operation\n");
    }
} ConcreteImplementorA;

typedef struct RefinedAbstraction {
    Implementor *impl;
    RefinedAbstraction(Implementor *impl) : impl(impl) {}
    void operation() {
        printf("RefinedAbstraction operation\n");
        impl->operationImpl();
    }
} RefinedAbstraction;

int main() {
    srand(time(0));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory Method Pattern
    Product* product = createProduct("ConcreteProduct1");
    product->use();
    free(product);

    // Bridge Pattern
    Implementor *impl = (Implementor*)malloc(sizeof(ConcreteImplementorA));
    RefinedAbstraction *ra = new RefinedAbstraction(impl);
    ra->operation();
    delete ra;
    free(impl);

    return 0;
}