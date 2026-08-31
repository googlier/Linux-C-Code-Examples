#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

typedef struct {
    int value;
} Product;

int Product_create(int value) {
    Product *p = (Product *)malloc(sizeof(Product));
    p->value = value;
    return (int)p;
}

Factory Product_factory = {
    .create = Product_create
};

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton *Singleton_instance = NULL;

Singleton* Singleton_get_instance(int value) {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton *)malloc(sizeof(Singleton));
        Singleton_instance->value = value;
    }
    return Singleton_instance;
}

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int target = rand() % 100;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Product *product = (Product *)Product_factory.create(array[i]);
        if (product->value == target) {
            Singleton *singleton = Singleton_get_instance(target);
            printf("Target %d found at index %d\n", target, i);
            break;
        }
        free(product);
    }

    return 0;
}