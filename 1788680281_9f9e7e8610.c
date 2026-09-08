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
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Method Design Pattern
struct Product {
    virtual void use() = 0;
};

struct ConcreteProductA : public Product {
    void use() {
        printf("Using ConcreteProductA\n");
    }
};

struct ConcreteProductB : public Product {
    void use() {
        printf("Using ConcreteProductB\n");
    }
};

struct Creator {
    virtual Product* factoryMethod() = 0;
};

struct ConcreteCreatorA : public Creator {
    Product* factoryMethod() {
        return new ConcreteProductA();
    }
};

struct ConcreteCreatorB : public Creator {
    Product* factoryMethod() {
        return new ConcreteProductB();
    }
};

int main() {
    srand(time(NULL));

    Creator* creator;
    if (rand() % 2 == 0) {
        creator = new ConcreteCreatorA();
    } else {
        creator = new ConcreteCreatorB();
    }

    Product* product = creator->factoryMethod();
    product->use();

    delete product;
    delete creator;

    struct Singleton* singleton = getInstance();
    singleton->data++;
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}