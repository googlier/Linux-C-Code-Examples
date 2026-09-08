#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL;

class Singleton {
private:
    int data;
    Singleton() : data(0) {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getData() {
        return data;
    }

    void setData(int value) {
        data = value;
    }
};

// Factory Design Pattern
class Product {
public:
    virtual void use() = 0;
};

class ConcreteProductA : public Product {
public:
    void use() override {
        printf("Using ConcreteProductA\n");
    }
};

class ConcreteProductB : public Product {
public:
    void use() override {
        printf("Using ConcreteProductB\n");
    }
};

class Factory {
public:
    virtual Product* createProduct() = 0;
};

class ConcreteFactoryA : public Factory {
public:
    Product* createProduct() override {
        return new ConcreteProductA();
    }
};

class ConcreteFactoryB : public Factory {
public:
    Product* createProduct() override {
        return new ConcreteProductB();
    }
};

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = Singleton::getInstance();
    singleton->setData(rand() % 100);
    printf("Singleton data: %d\n", singleton->getData());

    // Using Factory
    Factory* factory = rand() % 2 ? new ConcreteFactoryA() : new ConcreteFactoryB();
    Product* product = factory->createProduct();
    product->use();

    delete product;
    delete factory;

    return 0;
}