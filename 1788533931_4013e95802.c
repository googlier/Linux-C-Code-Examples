#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(className) \
    ((className*)getInstance())

class Singleton {
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Singleton instance\n");
    }
};
Singleton* Singleton::instance = NULL;

// Factory Design Pattern
enum ProductType {
    PRODUCT_A,
    PRODUCT_B
};

class Product {
public:
    virtual void use() = 0;
    virtual ~Product() {}
};

class ProductA : public Product {
public:
    void use() override {
        printf("Using Product A\n");
    }
};

class ProductB : public Product {
public:
    void use() override {
        printf("Using Product B\n");
    }
};

class Creator {
public:
    virtual Product* createProduct(ProductType type) = 0;
    virtual ~Creator() {}
};

class ConcreteCreator : public Creator {
public:
    Product* createProduct(ProductType type) override {
        switch (type) {
            case PRODUCT_A:
                return new ProductA();
            case PRODUCT_B:
                return new ProductB();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));

    Singleton* singleton = GET_SINGLETON_INSTANCE(Singleton);
    singleton->showMessage();

    Creator* creator = new ConcreteCreator();
    ProductType productType = (ProductType)(rand() % 2);
    Product* product = creator->createProduct(productType);
    product->use();

    delete product;
    delete creator;

    return 0;
}