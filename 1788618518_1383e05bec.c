#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProduct1 {
    void use() {
        printf("Using Product 1\n");
    }
} ConcreteProduct1;

typedef struct ConcreteProduct2 {
    void use() {
        printf("Using Product 2\n");
    }
} ConcreteProduct2;

Product* createProduct(int type) {
    if (type == 1) {
        static ConcreteProduct1 product1;
        return (Product*)&product1;
    } else {
        static ConcreteProduct2 product2;
        return (Product*)&product2;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int type = rand() % 2 + 1;
    Product* product = createProduct(type);
    product->use();

    return 0;
}