#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
typedef struct {
    int data;
    int *array;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->array = (int*)malloc(SIZE * sizeof(int));
        instance->size = SIZE;
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory pattern implementation
typedef struct {
    int value;
} Product;

typedef struct {
    Product* (*createProduct)();
} Creator;

Creator creator = {
    .createProduct = NULL
};

void setCreator(Creator c) {
    creator = c;
}

Product* createProduct() {
    return creator.createProduct();
}

Product* concreteProduct() {
    Product *p = (Product*)malloc(sizeof(Product));
    p->value = rand() % 100;
    return p;
}

int main() {
    // Setting the factory method
    creator.createProduct = concreteProduct;

    // Singleton pattern usage
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory pattern usage
    Product *product = createProduct();
    printf("Product value: %d\n", product->value);

    free(product);
    free(singleton->array);
    free(singleton);

    return 0;
}