#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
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

Factory* getFactory(char* type) {
    if (strcmp(type, "A") == 0) {
        static Factory factory = { .createProduct = (Product* (*)())malloc(sizeof(ConcreteProductA)) };
        return &factory;
    } else if (strcmp(type, "B") == 0) {
        static Factory factory = { .createProduct = (Product* (*)())malloc(sizeof(ConcreteProductB)) };
        return &factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char type = rand() % 2 == 0 ? 'A' : 'B';
    Factory* factory = getFactory(&type);
    Product* product = factory->createProduct();
    product->use();

    return 0;
}