#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* get_singleton_instance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 0;
    }
    instance->instance_count++;
    if (instance->instance_count > MAX_INSTANCES) {
        fprintf(stderr, "Too many instances created\n");
        exit(1);
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*operation)();
} Product;

typedef struct Creator {
    Product* (*factory_method)();
} Creator;

Product* create_product() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->operation = NULL;
    return product;
}

Creator* get_creator() {
    static Creator* creator = NULL;
    if (creator == NULL) {
        creator = (Creator*)malloc(sizeof(Creator));
        creator->factory_method = create_product;
    }
    return creator;
}

// Usage
int main() {
    Singleton* singleton = get_singleton_instance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    Creator* creator = get_creator();
    Product* product = creator->factory_method();
    printf("Product created\n");

    return 0;
}