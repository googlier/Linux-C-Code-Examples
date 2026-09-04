#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % 100;
    }
    return singleton_instance;
}

// Factory Method Design Pattern
typedef struct {
    int value;
    void (*use)();
} Product;

typedef struct {
    Product* (*create)();
} Factory;

Product* create_concrete_product() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = rand() % 100;
    product->use = NULL; // Placeholder for use function
    return product;
}

Factory factory = {
    .create = create_concrete_product
};

int main() {
    srand(time(NULL));

    int* singleton = get_singleton_instance();
    printf("Singleton Value: %d\n", *singleton);

    Product* product = factory.create();
    printf("Product Value: %d\n", product->value);

    free(product);

    return 0;
}