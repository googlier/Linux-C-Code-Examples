#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand();
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Creator;

typedef struct {
    Creator creator;
    void (*use)();
} Product;

void createProduct1() {
    printf("Creating Product 1\n");
}

void useProduct1() {
    printf("Using Product 1\n");
}

void createProduct2() {
    printf("Creating Product 2\n");
}

void useProduct2() {
    printf("Using Product 2\n");
}

Product* factoryMethod(char *productType) {
    Product *product;
    if (strcmp(productType, "1") == 0) {
        product = (Product*)malloc(sizeof(Product));
        product->creator.create = createProduct1;
        product->use = useProduct1;
    } else if (strcmp(productType, "2") == 0) {
        product = (Product*)malloc(sizeof(Product));
        product->creator.create = createProduct2;
        product->use = useProduct2;
    } else {
        return NULL;
    }
    return product;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Instance: %d\n", singleton->instance);

    char productType[2];
    printf("Enter Product Type (1 or 2): ");
    scanf("%s", productType);

    Product *product = factoryMethod(productType);
    if (product != NULL) {
        product->creator.create();
        product->use();
        free(product);
    } else {
        printf("Invalid Product Type\n");
    }

    return 0;
}