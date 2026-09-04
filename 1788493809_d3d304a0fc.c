#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
} Product;

Product* createProduct(int type) {
    if (type == 1) {
        Product* p = (Product*)malloc(sizeof(Product));
        p->type = 1;
        return p;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = rand() % 100;
    printf("Singleton value: %d\n", singletonInstance->value);

    // Using Factory Pattern
    int type = rand() % 2 + 1;
    Product* product = createProduct(type);
    if (product != NULL) {
        printf("Product type: %d\n", product->type);
        free(product);
    } else {
        printf("Product creation failed\n");
    }

    return 0;
}