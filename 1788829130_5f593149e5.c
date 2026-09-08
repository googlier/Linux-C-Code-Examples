#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProductA {
    void (*use)(struct Product*);
} ConcreteProductA;

void useConcreteProductA(struct Product* product) {
    printf("Using ConcreteProductA\n");
}

ConcreteProductA* createConcreteProductA() {
    ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
    product->use = useConcreteProductA;
    return product;
}

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

void useProduct(Product* product) {
    product->use(product);
}

typedef struct ConcreteCreatorA {
    Product* (*factoryMethod)();
} ConcreteCreatorA;

Product* createProductA() {
    return (Product*)createConcreteProductA();
}

ConcreteCreatorA* createConcreteCreatorA() {
    ConcreteCreatorA* creator = (ConcreteCreatorA*)malloc(sizeof(ConcreteCreatorA));
    creator->factoryMethod = createProductA;
    return creator;
}

int main() {
    srand(time(0));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern
    Creator* creator = createConcreteCreatorA();
    Product* product = creator->factoryMethod();
    useProduct(product);

    // Clean up
    free(singleton);
    free(creator);
    free(product);

    return 0;
}