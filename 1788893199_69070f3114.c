#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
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

class Creator {
public:
    virtual Product* createProduct() = 0;
};

class ConcreteCreatorA : public Creator {
public:
    Product* createProduct() override {
        return new ConcreteProductA();
    }
};

class ConcreteCreatorB : public Creator {
public:
    Product* createProduct() override {
        return new ConcreteProductB();
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        Creator* creator = new ConcreteCreatorA();
        Product* product = creator->createProduct();
        product->use();
        delete product;
        delete creator;
    } else {
        Creator* creator = new ConcreteCreatorB();
        Product* product = creator->createProduct();
        product->use();
        delete product;
        delete creator;
    }

    Singleton* singleton = Singleton::getInstance();
    singleton->doSomething();

    return 0;
}