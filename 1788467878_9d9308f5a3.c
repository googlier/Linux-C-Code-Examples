#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instance.instance_count++;
    }
    return &instance;
}

// Factory design pattern
typedef struct {
    int type;
    void (*operation)();
} Product;

void product1Operation() {
    printf("Product 1 operation\n");
}

void product2Operation() {
    printf("Product 2 operation\n");
}

Product* createProduct(int type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->type = type;
    if (type == 1) {
        product->operation = product1Operation;
    } else if (type == 2) {
        product->operation = product2Operation;
    }
    return product;
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Using Factory
    int productType = rand() % 2 + 1;
    Product* product = createProduct(productType);
    product->operation();

    free(product);

    return 0;
}