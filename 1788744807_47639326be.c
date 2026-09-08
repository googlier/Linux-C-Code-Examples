#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->data = rand() % 100;
    }
    return Singleton::instance;
}

// Factory Method Design Pattern
struct Product {
    virtual void use() = 0;
};

struct ConcreteProductA : public Product {
    void use() override {
        printf("Using ConcreteProductA\n");
    }
};

struct ConcreteProductB : public Product {
    void use() override {
        printf("Using ConcreteProductB\n");
    }
};

class Creator {
public:
    virtual Product* factoryMethod() = 0;
    void someOperation() {
        Product* product = factoryMethod();
        product->use();
    }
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
    srand(time(NULL));

    Creator* creatorA = new ConcreteCreatorA();
    creatorA->someOperation();

    Creator* creatorB = new ConcreteCreatorB();
    creatorB->someOperation();

    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    free(singleton);
    free(creatorA);
    free(creatorB);

    return 0;
}