#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    struct Singleton* getInstance(int value) {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->value = value;
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Factory Method Design Pattern
struct Product {
    virtual void use() = 0;
};

struct ConcreteProduct : public Product {
    void use() {
        printf("Using ConcreteProduct\n");
    }
};

struct Creator {
    virtual Product* createProduct() = 0;
};

struct ConcreteCreator : public Creator {
    Product* createProduct() {
        return new ConcreteProduct();
    }
};

int main() {
    srand(time(NULL));

    int value = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    Creator* creator = new ConcreteCreator();
    Product* product = creator->createProduct();
    product->use();

    delete product;
    delete creator;

    return 0;
}