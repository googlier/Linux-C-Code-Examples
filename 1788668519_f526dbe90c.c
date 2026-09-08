#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setValue(int newValue) {
    getInstance()->value = newValue;
}

int getValue() {
    return getInstance()->value;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

void useProductA() {
    printf("Using Product A\n");
}

void useProductB() {
    printf("Using Product B\n");
}

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)malloc(sizeof(Product));
        ((Product*)malloc(sizeof(Product)))->use = useProductA;
    } else if (type == 'B') {
        return (Product*)malloc(sizeof(Product));
        ((Product*)malloc(sizeof(Product)))->use = useProductB;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", getValue());
    setValue(rand() % 100);
    printf("Updated Value: %d\n", getValue());

    // Using Factory
    char productType = rand() % 2 + 'A';
    Product* product = createProduct(productType);
    product->use();

    return 0;
}