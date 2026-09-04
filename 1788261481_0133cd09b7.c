#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *get_singleton() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < instance.size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)();
} Creator;

typedef struct {
    int *data;
    int size;
} ConcreteProduct;

ConcreteProduct *create_product() {
    ConcreteProduct *product = (ConcreteProduct *)malloc(sizeof(ConcreteProduct));
    product->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    product->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < product->size; i++) {
        product->data[i] = rand() % 100;
    }
    return product;
}

Creator *get_creator() {
    static Creator creator;
    if (creator.create == NULL) {
        creator.create = create_product;
    }
    return &creator;
}

int main() {
    Singleton *singleton = get_singleton();
    Creator *creator = get_creator();
    ConcreteProduct *product = (ConcreteProduct *)creator->create();

    printf("Singleton Data: ");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    printf("Product Data: ");
    for (int i = 0; i < product->size; i++) {
        printf("%d ", product->data[i]);
    }
    printf("\n");

    free(singleton->data);
    free(singleton);
    free(product->data);
    free(product);

    return 0;
}