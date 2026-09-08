#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    Singleton(int v) : value(v) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = new Singleton(value);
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
    srand(time(NULL));

    int value = rand() % 100;
    struct Singleton* singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    Factory* factory = (rand() % 2 == 0) ? new ConcreteFactoryA() : new ConcreteFactoryB();
    Product* product = factory->createProduct();
    product->use();

    delete product;
    delete factory;

    return 0;
}