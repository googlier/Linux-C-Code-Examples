#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

typedef struct {
    void (*operation)();
} Product;

Product* createProduct(int type) {
    if (type == 1) {
        return (Product*)malloc(sizeof(Product));
    } else {
        return NULL;
    }
}

void operation1() {
    printf("Operation 1\n");
}

Creator* createCreator(int type) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    if (type == 1) {
        creator->create = createProduct;
        creator->operation = operation1;
    }
    return creator;
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Creator* creator = createCreator(1);
    Product* product = creator->create(1);
    if (product) {
        creator->operation();
        free(product);
    }
    free(creator);

    return 0;
}