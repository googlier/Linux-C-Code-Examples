#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
#define GET_SINGLETON(class_name) ((class_name*) malloc(sizeof(class_name)))

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = GET_SINGLETON(Singleton);
        instance->value = rand() % MAX;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

typedef struct {
    int value;
} Product;

int createProduct() {
    Product* product = GET_SINGLETON(Product);
    product->value = rand() % MAX;
    return product->value;
}

Factory factory = {createProduct};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int product = factory.create();
    printf("Product Value: %d\n", product);

    return 0;
}