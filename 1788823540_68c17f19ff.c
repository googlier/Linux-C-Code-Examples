#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int val) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = val;
    }
    return instance;
}

// Factory Design Pattern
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

class Factory {
public:
    static Product* createProduct(char type) {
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
    int randomValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomValue);

    char choice = 'A' + rand() % 2;
    Product* product = Factory::createProduct(choice);
    product->use();

    printf("Singleton value: %d\n", singleton->value);

    free(product);
    free(singleton);

    return 0;
}