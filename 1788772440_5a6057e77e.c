#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Factory Method Pattern
typedef struct {
    void (*create)(void);
} Factory;

typedef struct {
    int data;
} Product;

void createProductA(void) {
    Product *product = (Product *)malloc(sizeof(Product));
    product->data = rand() % 100;
    printf("Product A created with data: %d\n", product->data);
    free(product);
}

void createProductB(void) {
    Product *product = (Product *)malloc(sizeof(Product));
    product->data = rand() % 100;
    printf("Product B created with data: %d\n", product->data);
    free(product);
}

Factory factories[] = {
    {createProductA},
    {createProductB}
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int factoryIndex = rand() % 2;
        factories[factoryIndex].create();
    }

    return 0;
}