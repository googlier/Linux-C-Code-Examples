#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = 0;
        }
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*createInstance)();
} FactoryMethod;

typedef struct {
    int data;
} ConcreteProduct;

ConcreteProduct* createConcreteProduct() {
    ConcreteProduct *product = (ConcreteProduct*)malloc(sizeof(ConcreteProduct));
    if (product != NULL) {
        product->data = rand() % 100;
    }
    return product;
}

FactoryMethod *getFactoryMethod() {
    static FactoryMethod *factoryMethod = NULL;
    if (factoryMethod == NULL) {
        factoryMethod = (FactoryMethod*)malloc(sizeof(FactoryMethod));
        if (factoryMethod != NULL) {
            factoryMethod->createInstance = createConcreteProduct;
        }
    }
    return factoryMethod;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    singleton->data = rand() % 100;

    FactoryMethod *factoryMethod = getFactoryMethod();
    ConcreteProduct *product = (ConcreteProduct*)factoryMethod->createInstance();

    printf("Singleton Data: %d\n", singleton->data);
    printf("Product Data: %d\n", product->data);

    free(singleton);
    free(product);

    return 0;
}