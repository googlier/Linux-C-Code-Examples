#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }

    return instance;
}

// Factory Design Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} Type;

typedef struct {
    void (*operation)();
} Product;

Product* createProduct(Type type) {
    Product* product = (Product*)malloc(sizeof(Product));
    if (type == TYPE_A) {
        product->operation = (void(*)())printf("Type A operation\n");
    } else if (type == TYPE_B) {
        product->operation = (void(*)())printf("Type B operation\n");
    }
    return product;
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Usage
    Type type = rand() % 2;
    Product* product = createProduct(type);
    product->operation();

    return 0;
}