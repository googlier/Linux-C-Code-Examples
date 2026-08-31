#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE() (instance == NULL ? (instance = new Singleton()) : instance)
#define DELETE_INSTANCE() delete instance

class Singleton {
private:
    int data;
    Singleton() : data(rand() % 100) {}
public:
    static Singleton* getInstance() {
        return GET_INSTANCE();
    }
    int getData() {
        return data;
    }
    void setData(int value) {
        data = value;
    }
    ~Singleton() {}
};

// Factory Method Design Pattern
class Product {
public:
    virtual void use() = 0;
    virtual ~Product() {}
};

class ConcreteProduct : public Product {
public:
    void use() override {
        printf("Using product with data: %d\n", Singleton::getInstance()->getData());
    }
};

class Creator {
public:
    virtual Product* createProduct() = 0;
    virtual ~Creator() {}
};

class ConcreteCreator : public Creator {
public:
    Product* createProduct() override {
        return new ConcreteProduct();
    }
};

int main() {
    srand(time(NULL));
    Creator* creator = new ConcreteCreator();
    Product* product = creator->createProduct();
    product->use();
    DELETE_INSTANCE();
    delete product;
    delete creator;
    return 0;
}