#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
enum ProductType {
    PRODUCT_A,
    PRODUCT_B
};

struct Product {
    virtual void use() = 0;
};

struct ConcreteProductA : public Product {
    void use() {
        printf("Using Product A\n");
    }
};

struct ConcreteProductB : public Product {
    void use() {
        printf("Using Product B\n");
    }
};

struct Creator {
    virtual Product* factoryMethod(enum ProductType type) = 0;
};

struct ConcreteCreator : public Creator {
    Product* factoryMethod(enum ProductType type) {
        switch (type) {
            case PRODUCT_A:
                return new ConcreteProductA();
            case PRODUCT_B:
                return new ConcreteProductB();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Method Pattern Usage
    Creator* creator = new ConcreteCreator();
    enum ProductType type = (enum ProductType)(rand() % 2);
    Product* product = creator->factoryMethod(type);
    product->use();
    delete product;
    delete creator;

    return 0;
}