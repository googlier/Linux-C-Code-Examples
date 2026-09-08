#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

typedef struct {
    int data;
} Product;

void createProduct(void) {
    Product *product = (Product *)malloc(sizeof(Product));
    product->data = rand() % 100;
    printf("Product created with data: %d\n", product->data);
    free(product);
}

Factory factory = {createProduct};

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton *singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    // Factory Usage
    factory.create();

    return 0;
}