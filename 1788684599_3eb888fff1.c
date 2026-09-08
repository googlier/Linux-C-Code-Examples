#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance[MAX_INSTANCE] = { NULL };

    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->value = value;
        instance[0]->instance_count = 1;
    } else {
        instance[0]->instance_count++;
    }

    return instance[0];
}

// Factory Pattern
typedef struct Product {
    int id;
    struct Product *(*createProduct)();
} Product;

Product* createProduct(int id) {
    Product *product = (Product*)malloc(sizeof(Product));
    product->id = id;
    product->createProduct = createProduct;
    return product;
}

// Factory function for creating products
Product* factoryCreateProduct(int id) {
    return createProduct(id);
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton *singleton1 = getInstance(10);
    Singleton *singleton2 = getInstance(20);
    printf("Singleton 1 value: %d\n", singleton1->value);
    printf("Singleton 2 value: %d\n", singleton2->value);
    printf("Singleton 1 count: %d\n", singleton1->instance_count);
    printf("Singleton 2 count: %d\n", singleton2->instance_count);

    // Factory Pattern Usage
    Product *product1 = factoryCreateProduct(1);
    Product *product2 = factoryCreateProduct(2);
    printf("Product 1 ID: %d\n", product1->id);
    printf("Product 2 ID: %d\n", product2->id);

    free(singleton1);
    free(singleton2);
    free(product1);
    free(product2);

    return 0;
}