#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].data = 42;
        instanceCount++;
        return &instance[0];
    } else {
        return NULL;
    }
}

// Factory Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

void productA() {
    printf("Using Product A\n");
}

void productB() {
    printf("Using Product B\n");
}

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)productA;
    } else if (type == 'B') {
        return (Product*)productB;
    }
    return NULL;
}

int main() {
    Singleton* singleton = getInstance();
    if (singleton) {
        printf("Singleton Data: %d\n", singleton->data);
    } else {
        printf("Singleton instance limit reached\n");
    }

    Product* product = createProduct('A');
    if (product) {
        product->use();
    }

    product = createProduct('B');
    if (product) {
        product->use();
    }

    return 0;
}