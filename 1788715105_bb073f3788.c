#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
    void (*operate)(void);
} Product;

void ProductA(void) {
    printf("Product A\n");
}

void ProductB(void) {
    printf("Product B\n");
}

Product* createProduct(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    if (type == 1) {
        product->operate = ProductA;
    } else {
        product->operate = ProductB;
    }
    return product;
}

int main() {
    // Create Singleton instance
    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    // Create Product using Factory
    Product* product = createProduct(1);
    product->operate();

    // Clean up
    free(product);

    return 0;
}