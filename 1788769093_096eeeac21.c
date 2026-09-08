#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL;
#define GET_INSTANCE if (instance == NULL) instance = new Singleton();
#define DELETE_INSTANCE if (instance != NULL) { delete instance; instance = NULL; }

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}

public:
    static Singleton* getInstance() {
        GET_INSTANCE
        return instance;
    }

    void showMessage() {
        printf("Singleton Pattern Message\n");
    }
};

// Factory Method Pattern
class Product {
public:
    virtual void use() = 0;
    virtual ~Product() {}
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

class Creator {
public:
    virtual Product* factoryMethod() = 0;
    virtual ~Creator() {}
};

class ConcreteCreatorA : public Creator {
public:
    Product* factoryMethod() override {
        return new ConcreteProductA();
    }
};

class ConcreteCreatorB : public Creator {
public:
    Product* factoryMethod() override {
        return new ConcreteProductB();
    }
};

int main() {
    srand(time(0));

    Creator* creator = (rand() % 2 == 0) ? new ConcreteCreatorA() : new ConcreteCreatorB();
    Product* product = creator->factoryMethod();
    product->use();
    delete product;
    delete creator;

    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();
    DELETE_INSTANCE

    return 0;
}