#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Pattern Implementation
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* createConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void(*)())printf("Using Concrete Product\n");
    return product;
}

Creator creator = {
    .createProduct = createConcreteProduct
};

// Bridge Pattern Implementation
typedef struct Implementor {
    void (*operationImpl)();
} Implementor;

typedef struct Abstraction {
    Implementor* implementor;
    void (*operation)();
} Abstraction;

void operationImpl() {
    printf("Implementor operation\n");
}

void operation(Abstraction* abstraction) {
    abstraction->implementor->operationImpl();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    // Factory Method Pattern Usage
    Product* product = creator.createProduct();
    product->use();

    // Bridge Pattern Usage
    Implementor implementor = {
        .operationImpl = operationImpl
    };
    Abstraction abstraction = {
        .implementor = &implementor,
        .operation = operation
    };
    abstraction.operation();

    return 0;
}