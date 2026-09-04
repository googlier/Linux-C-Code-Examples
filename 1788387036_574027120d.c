#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;

    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }

    void setData(int value) {
        instance->data = value;
    }

    int getData() {
        return instance->data;
    }

    ~Singleton() {
        free(instance);
    }
};

struct Singleton* Singleton::instance = NULL;

// Factory Method Design Pattern
struct Product {
    virtual void use() = 0;
};

struct ConcreteProduct : public Product {
    void use() override {
        printf("Using ConcreteProduct\n");
    }
};

struct Creator {
    virtual Product* factoryMethod() = 0;
    void someOperation() {
        Product* product = factoryMethod();
        product->use();
        delete product;
    }
};

struct ConcreteCreator : public Creator {
    Product* factoryMethod() override {
        return new ConcreteProduct();
    }
};

int main() {
    srand(time(0));

    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->getData());

    Creator* creator = new ConcreteCreator();
    creator->someOperation();

    delete creator;

    return 0;
}