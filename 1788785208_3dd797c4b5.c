#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int d) : data(d) {}
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* getInstance(int data) {
    if (instance == nullptr) {
        instance = new Singleton(data);
    }
    return instance;
}

// Factory Pattern
enum ProductType { PROD_A, PROD_B };

struct Product {
    virtual void use() = 0;
};

struct ProductA : public Product {
    void use() override {
        printf("Using Product A\n");
    }
};

struct ProductB : public Product {
    void use() override {
        printf("Using Product B\n");
    }
};

struct Factory {
    virtual Product* createProduct(ProductType type) = 0;
};

struct ConcreteFactory : public Factory {
    Product* createProduct(ProductType type) override {
        switch (type) {
            case PROD_A: return new ProductA();
            case PROD_B: return new ProductB();
            default: return nullptr;
        }
    }
};

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* s1 = getInstance(10);
    Singleton* s2 = getInstance(20);
    printf("Singleton Data: %d\n", s1->data);
    printf("Singleton Data: %d\n", s2->data);

    // Factory Usage
    Factory* factory = new ConcreteFactory();
    ProductType type = rand() % 2 == 0 ? PROD_A : PROD_B;
    Product* product = factory->createProduct(type);
    if (product != nullptr) {
        product->use();
        delete product;
    }
    delete factory;

    return 0;
}