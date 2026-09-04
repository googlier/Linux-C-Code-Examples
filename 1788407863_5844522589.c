#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance_count = 0;
    }
    instance->instance_count++;
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*createInstance)();
} Creator;

typedef struct {
    int data;
} Product;

Product* createProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = rand() % 100;
    return product;
}

Creator* getCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->createInstance = createProduct;
    return creator;
}

int main() {
    srand(time(0));

    Singleton* singleton = getSingleton();
    printf("Singleton instance count: %d\n", singleton->instance_count);

    Creator* creator = getCreator();
    Product* product = creator->createInstance();
    printf("Product data: %d\n", product->data);

    free(product);
    free(creator);
    free(singleton);

    return 0;
}