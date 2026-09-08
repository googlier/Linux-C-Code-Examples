#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    int id;
    void (*use)(struct Product*);
} Product;

void useProduct(Product* product) {
    printf("Using product with id: %d\n", product->id);
}

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    product->use = useProduct;
    return product;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    Product* product1 = createProduct(1);
    product1->use(product1);
    free(product1);

    Product* product2 = createProduct(2);
    product2->use(product2);
    free(product2);

    return 0;
}