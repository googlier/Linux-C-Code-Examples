#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Factory Method Pattern
typedef struct {
    void (*create)();
    void (*destroy)();
} Product;

typedef struct {
    Product* (*createProduct)();
} Creator;

void productA() {
    printf("Product A created\n");
}

void destroyProductA() {
    printf("Product A destroyed\n");
}

Product productATemplate = { productA, destroyProductA };

Product* createProductA() {
    return &productATemplate;
}

void creatorA() {
    Product* product = createProductA();
    product->create();
    product->destroy();
}

Creator creatorATemplate = { creatorA };

Creator* getCreator() {
    return &creatorATemplate;
}

int main() {
    Creator* creator = getCreator();
    creator->createProduct();
    return 0;
}