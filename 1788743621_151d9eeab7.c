#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct ConcreteProduct {
    void use(void);
} ConcreteProduct;

void ConcreteProduct_use(void) {
    printf("Using a ConcreteProduct\n");
}

Product* createProduct(int type) {
    if (type == 1) {
        Product* product = (Product*)malloc(sizeof(Product));
        product->use = ConcreteProduct_use;
        return product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Singleton Data: %d\n", singleton1->data);
    printf("Singleton Data (Same Instance): %d\n", singleton2->data);

    // Factory Method Pattern Usage
    Product* product = createProduct(rand() % 2 + 1);
    if (product != NULL) {
        product->use();
        free(product);
    }

    return 0;
}