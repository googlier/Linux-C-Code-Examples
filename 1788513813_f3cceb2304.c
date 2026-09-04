#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* (*factory_function)(int);

typedef struct {
    int data;
} Product;

Product* create_product(int data) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = data;
    return product;
}

typedef struct {
    void (*create)(int);
} Factory;

Factory* create_factory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = create_product;
    return factory;
}

void use_factory(Factory* factory, int data) {
    Product* product = factory->create(data);
    printf("Data: %d\n", product->data);
    free(product);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        factory_function = (void* (*)(int))create_factory;
    } else {
        factory_function = (void* (*)(int))create_product;
    }

    Factory* factory = (Factory*)factory_function(0);

    use_factory(factory, 42);

    free(factory);

    return 0;
}