```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*operation)();
} Product;

typedef struct {
    Product* (*createProduct)();
} Factory;

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->operation = []() {
        printf("Operation A\n");
    };
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->operation = []() {
        printf("Operation B\n");
    };
    return product;
}

Factory* createFactory(char type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 'A') {
        factory->createProduct = createProductA;
    } else if (type == 'B') {
        factory->createProduct = createProductB;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    char factoryType = rand() % 2 == 0 ? 'A' : 'B';
    Factory* factory = createFactory(factoryType);
    Product* product = factory->createProduct();
    product->operation();
    free(product);
    free(factory);
    return 0;
}
```