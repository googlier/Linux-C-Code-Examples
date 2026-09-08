#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
} Singleton;

Singleton *getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].value = rand() % 100;
        count++;
    }
    return instances;
}

// Factory Method Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product *(*createProduct)(void);
} Creator;

Product *createConcreteProduct(void) {
    Product *product = (Product *)malloc(sizeof(Product));
    product->use = []() {
        printf("Using product\n");
    };
    return product;
}

Creator *getCreator(void) {
    static Creator creator;
    creator.createProduct = createConcreteProduct;
    return &creator;
}

int main() {
    srand(time(NULL));
    Singleton *singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    Creator *creator = getCreator();
    Product *product = creator->createProduct();
    product->use();

    free(product);
    return 0;
}