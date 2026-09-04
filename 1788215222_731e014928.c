#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int (*use)();
} Product;

typedef struct ProductA {
    int value;
    struct Product *product;
} ProductA;

int useProductA() {
    struct ProductA *productA = (struct ProductA*) getInstance();
    return productA->value;
}

Product* createProduct(int type) {
    if (type == 1) {
        struct ProductA *productA = (struct ProductA*) malloc(sizeof(struct ProductA));
        productA->value = rand() % 100;
        productA->product = (struct Product*) productA;
        return (Product*) productA;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    struct Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Product *product = createProduct(1);
    printf("ProductA value: %d\n", useProductA());

    return 0;
}