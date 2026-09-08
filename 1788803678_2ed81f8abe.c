#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* _instance = NULL

class Singleton {
private:
    SINGLETON_INSTANCE;
    int data;
    Singleton(int d) : data(d) {}
public:
    static Singleton* getInstance(int d) {
        if (_instance == NULL) {
            _instance = new Singleton(d);
        }
        return _instance;
    }
    int getData() {
        return data;
    }
    void setData(int d) {
        data = d;
    }
};

// Factory Design Pattern
#define FACTORY_INSTANCE static Factory* _instance = NULL

class Product {
public:
    virtual void use() = 0;
};

class ConcreteProductA : public Product {
public:
    void use() {
        printf("Using ConcreteProductA\n");
    }
};

class ConcreteProductB : public Product {
public:
    void use() {
        printf("Using ConcreteProductB\n");
    }
};

class Factory {
private:
    FACTORY_INSTANCE;
    Factory() {}
public:
    static Factory* getInstance() {
        if (_instance == NULL) {
            _instance = new Factory();
        }
        return _instance;
    }
    Product* createProduct(char type) {
        if (type == 'A') {
            return new ConcreteProductA();
        } else if (type == 'B') {
            return new ConcreteProductB();
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* singleton = Singleton::getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->getData());

    Factory* factory = Factory::getInstance();
    char productType = (rand() % 2 == 0) ? 'A' : 'B';
    Product* product = factory->createProduct(productType);
    product->use();

    delete product;

    return 0;
}