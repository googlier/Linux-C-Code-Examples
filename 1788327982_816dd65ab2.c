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
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct ProductA {
    void use(void) {
        printf("Using Product A\n");
    }
} ProductA;

typedef struct ProductB {
    void use(void) {
        printf("Using Product B\n");
    }
} ProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)malloc(sizeof(ProductA));
    } else if (type == 'B') {
        return (Product*)malloc(sizeof(ProductB));
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    char type = rand() % 2 == 0 ? 'A' : 'B';
    Product* product = createProduct(type);
    if (product != NULL) {
        product->use();
    }

    // Clean up
    free(singleton);
    free(product);

    return 0;
}