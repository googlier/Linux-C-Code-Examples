#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
        instance->instance = instance;
    }
    return instance;
}

void displaySingletonValue() {
    Singleton *singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);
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
    Product* (*createProduct)();
} Factory;

Factory* createConcreteFactory(char type) {
    if (type == 'A') {
        static Factory factory = { .createProduct = (Product* (*)())malloc(sizeof(ConcreteProductA)) };
        return &factory;
    } else if (type == 'B') {
        static Factory factory = { .createProduct = (Product* (*)())malloc(sizeof(ConcreteProductB)) };
        return &factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    displaySingletonValue();

    // Factory Usage
    Factory* factory = createConcreteFactory(rand() % 2 == 0 ? 'A' : 'B');
    Product* product = factory->createProduct();
    product->use();

    return 0;
}