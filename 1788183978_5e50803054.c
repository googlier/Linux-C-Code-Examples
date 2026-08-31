#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct ConcreteProductA {
    void (*use)(void);
} ConcreteProductA;

typedef struct ConcreteProductB {
    void (*use)(void);
} ConcreteProductB;

Product* create_product(char* type) {
    Product* product;
    if (strcmp(type, "A") == 0) {
        product = (Product*)malloc(sizeof(ConcreteProductA));
        product->use = (void (*)(void))ConcreteProductA_use;
    } else if (strcmp(type, "B") == 0) {
        product = (Product*)malloc(sizeof(ConcreteProductB));
        product->use = (void (*)(void))ConcreteProductB_use;
    } else {
        fprintf(stderr, "Unknown product type\n");
        exit(1);
    }
    return product;
}

void ConcreteProductA_use(void) {
    printf("Using Product A\n");
}

void ConcreteProductB_use(void) {
    printf("Using Product B\n");
}

int main() {
    srand(time(NULL));
    char type[2];
    type[0] = rand() % 26 + 'A';
    type[1] = '\0';
    Product* product = create_product(type);
    product->use();
    free(product);
    return 0;
}