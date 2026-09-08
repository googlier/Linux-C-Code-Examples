#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

void productA_use() {
    printf("Using Product A\n");
}

void productB_use() {
    printf("Using Product B\n");
}

Product* createProduct(char type) {
    if (type == 'A') {
        Product* product = (Product*)malloc(sizeof(Product));
        product->use = productA_use;
        return product;
    } else if (type == 'B') {
        Product* product = (Product*)malloc(sizeof(Product));
        product->use = productB_use;
        return product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char type = rand() % 2 ? 'A' : 'B';
    Product* product = createProduct(type);
    product->use();

    free(product);

    return 0;
}