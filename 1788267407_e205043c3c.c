#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE static Singleton* getInstance() { if (instance == NULL) { instance = new Singleton(); } return instance; }
#define DELETE_INSTANCE static void deleteInstance() { delete instance; instance = NULL; }

class Singleton {
private:
    SINGLETON_INSTANCE;
    Singleton() {}
    ~Singleton() {}
public:
    GET_INSTANCE
    DELETE_INSTANCE
    void doSomething() {
        printf("Singleton instance doing something.\n");
    }
};

// Factory Pattern Implementation
class Product {
public:
    virtual void use() = 0;
    virtual ~Product() {}
};

class ConcreteProduct : public Product {
public:
    void use() override {
        printf("Using ConcreteProduct.\n");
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
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        // Singleton Pattern Usage
        Singleton* singleton = Singleton::getInstance();
        singleton->doSomething();
        Singleton::deleteInstance();
    } else {
        // Factory Pattern Usage
        Creator* creator = new ConcreteCreator();
        Product* product = creator->createProduct();
        product->use();
        delete product;
        delete creator;
    }

    return 0;
}