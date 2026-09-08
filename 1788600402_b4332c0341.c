#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef enum { PRODUCT_A, PRODUCT_B } ProductType;

typedef struct {
    void (*use)(void);
} Product;

void useProductA(void) {
    printf("Using Product A\n");
}

void useProductB(void) {
    printf("Using Product B\n");
}

Product* createProduct(ProductType type) {
    Product* product;
    switch (type) {
        case PRODUCT_A:
            product = (Product*)malloc(sizeof(Product));
            product->use = useProductA;
            break;
        case PRODUCT_B:
            product = (Product*)malloc(sizeof(Product));
            product->use = useProductB;
            break;
        default:
            product = NULL;
            break;
    }
    return product;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = 42;

    printf("Singleton value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    ProductType type = rand() % 2 == 0 ? PRODUCT_A : PRODUCT_B;
    Product* product = createProduct(type);
    if (product != NULL) {
        product->use();
        free(product);
    }

    return 0;
}