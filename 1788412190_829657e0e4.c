#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Design Pattern
struct Product {
    virtual void use() = 0;
};

struct ConcreteProductA : public Product {
    void use() override {
        printf("Using ConcreteProductA\n");
    }
};

struct ConcreteProductB : public Product {
    void use() override {
        printf("Using ConcreteProductB\n");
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

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    Factory* factory;
    if (rand() % 2 == 0) {
        factory = new ConcreteFactoryA();
    } else {
        factory = new ConcreteFactoryB();
    }
    Product* product = factory->createProduct();
    product->use();

    delete product;
    delete factory;

    return 0;
}