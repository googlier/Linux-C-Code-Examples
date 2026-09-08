#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand();
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
} Product;

Product* createProduct(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    return product;
}

int main() {
    srand(time(0));

    // Create a singleton instance
    Singleton* singletonInstance = getInstance();
    printf("Singleton instance: %d\n", singletonInstance->instance);

    // Create products using factory pattern
    Product* product1 = createProduct(1);
    Product* product2 = createProduct(2);

    printf("Product 1 type: %d\n", product1->type);
    printf("Product 2 type: %d\n", product2->type);

    free(singletonInstance);
    free(product1);
    free(product2);

    return 0;
}