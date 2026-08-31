#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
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
        Product* p = (Product*)malloc(sizeof(Product));
        p->use = useProductA;
        return p;
    } else if (type == 'B') {
        Product* p = (Product*)malloc(sizeof(Product));
        p->use = useProductB;
        return p;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* s = getInstance();
    printf("Singleton Data: %d\n", s->data);

    // Factory Usage
    char type = rand() % 2 + 'A';
    Product* p = createProduct(type);
    p->use();

    free(s);
    free(p);

    return 0;
}