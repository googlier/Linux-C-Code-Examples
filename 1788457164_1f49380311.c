#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = (void(*)())printf;
    return product;
}

Creator* createCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createProduct;
    return creator;
}

int main() {
    srand(time(0));
    int data = rand() % 100;

    struct Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    Creator* creator = createCreator();
    Product* product = creator->factoryMethod();
    product->use("Product is used\n");

    free(singleton);
    free(creator);
    free(product);

    return 0;
}