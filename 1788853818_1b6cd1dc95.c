#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance(int data) {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Pattern
struct Product {
    void (*use)();
};

void useProductA() {
    printf("Using Product A\n");
}

void useProductB() {
    printf("Using Product B\n");
}

struct Product* createProduct(char type) {
    if (type == 'A') {
        static struct Product productA;
        productA.use = useProductA;
        return &productA;
    } else if (type == 'B') {
        static struct Product productB;
        productB.use = useProductB;
        return &productB;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char productType = 'A' + rand() % 2;

    struct Product* product = createProduct(productType);
    if (product != NULL) {
        product->use();
    }

    struct Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}