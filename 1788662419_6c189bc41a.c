#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Factory Design Pattern
typedef struct {
    void (*print)(void);
} Product;

void productA(void) {
    printf("Product A\n");
}

void productB(void) {
    printf("Product B\n");
}

Product* createProduct(char type) {
    if (type == 'A') {
        return (Product*)productA;
    } else if (type == 'B') {
        return (Product*)productB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    setData(instance, 42);

    char productType = rand() % 2 + 'A';
    Product* product = createProduct(productType);
    if (product != NULL) {
        product->print();
    }

    printf("Singleton Data: %d\n", getData(instance));

    return 0;
}