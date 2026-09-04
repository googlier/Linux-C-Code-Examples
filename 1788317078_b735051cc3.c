#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    int type;
    void (*operation)();
} Product;

void productA() {
    printf("Product A operation\n");
}

void productB() {
    printf("Product B operation\n");
}

Product* createProduct(int type) {
    if (type == 1) {
        Product* p = (Product*)malloc(sizeof(Product));
        p->type = 1;
        p->operation = productA;
        return p;
    } else if (type == 2) {
        Product* p = (Product*)malloc(sizeof(Product));
        p->type = 2;
        p->operation = productB;
        return p;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;

    Product* product = createProduct(choice);
    product->operation();

    Singleton* instance = getInstance(choice);
    printf("Singleton data: %d\n", instance->data);

    return 0;
}