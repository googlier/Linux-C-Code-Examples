#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
int* getInstance() {
    static int* instancePtr = NULL;
    if (!instancePtr) {
        instancePtr = &instance;
    }
    return instancePtr;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Product;

typedef struct {
    Product* createProduct();
} Creator;

void ConcreteProduct1() {
    printf("Creating Concrete Product 1\n");
}

Product* ConcreteProduct1Create() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->create = ConcreteProduct1;
    return product;
}

void ConcreteProduct2() {
    printf("Creating Concrete Product 2\n");
}

Product* ConcreteProduct2Create() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->create = ConcreteProduct2;
    return product;
}

Creator* ConcreteCreator1() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = ConcreteProduct1Create;
    return creator;
}

Creator* ConcreteCreator2() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = ConcreteProduct2Create;
    return creator;
}

int main() {
    srand(time(NULL));

    Creator* creator = NULL;
    Product* product = NULL;

    if (rand() % 2 == 0) {
        creator = ConcreteCreator1();
    } else {
        creator = ConcreteCreator2();
    }

    product = creator->createProduct();
    product->create();

    free(product);
    free(creator);

    return 0;
}