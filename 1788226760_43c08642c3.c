#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using Product B\n");
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*) malloc(sizeof(ConcreteProductA));
    } else if (type == 'B') {
        return (Product*) malloc(sizeof(ConcreteProductB));
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Usage
    char type = rand() % 2 == 0 ? 'A' : 'B';
    Product* product = createProduct(type);
    product->use();

    free(product);

    return 0;
}