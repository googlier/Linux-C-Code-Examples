#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} Type;

typedef struct {
    int id;
    char type;
} Product;

Product* createProduct(Type type) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = rand() % 100;
    product->type = type;
    return product;
}

void printProduct(Product* product) {
    if (product->type == TYPE_A) {
        printf("Product A, ID: %d\n", product->id);
    } else if (product->type == TYPE_B) {
        printf("Product B, ID: %d\n", product->id);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Product* productA = createProduct(TYPE_A);
    Product* productB = createProduct(TYPE_B);

    printProduct(productA);
    printProduct(productB);

    free(productA);
    free(productB);

    return 0;
}