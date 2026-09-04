#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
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
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)malloc(sizeof(ConcreteProductA));
    } else if (type == 'B') {
        return (Product*)malloc(sizeof(ConcreteProductB));
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory
    char type = (rand() % 2 == 0) ? 'A' : 'B';
    Product* product = createProduct(type);
    if (product != NULL) {
        product->use();
        free(product);
    }

    return 0;
}