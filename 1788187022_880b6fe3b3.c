#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
struct Product {
    virtual void use() = 0;
};

struct ConcreteProductA : public Product {
    void use() override {
        printf("Using Product A\n");
    }
};

struct ConcreteProductB : public Product {
    void use() override {
        printf("Using Product B\n");
    }
};

struct Factory {
    virtual Product* createProduct() = 0;
};

struct ConcreteFactoryA : public Factory {
    Product* createProduct() override {
        return new ConcreteProductA();
    }
};

struct ConcreteFactoryB : public Factory {
    Product* createProduct() override {
        return new ConcreteProductB();
    }
};

int main() {
    srand(time(0));
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = rand() % 2 == 0 ? (Factory*)new ConcreteFactoryA() : (Factory*)new ConcreteFactoryB();
    Product* product = factory->createProduct();
    product->use();

    delete product;
    if (factory != NULL) {
        delete factory;
    }

    return 0;
}