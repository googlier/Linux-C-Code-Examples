#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITEMS 10

typedef struct {
    int items[MAX_ITEMS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_ITEMS; i++) {
            instance.items[i] = rand() % 100;
        }
        instance.count = MAX_ITEMS;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*print)(void);
} Product;

typedef struct {
    Product* products[MAX_ITEMS];
    int count;
} Factory;

Factory* getFactory() {
    static Factory factory;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_ITEMS; i++) {
            factory.products[i] = (Product*)malloc(sizeof(Product));
            factory.products[i]->print = (void (*)(void))(&printf);
        }
        factory.count = MAX_ITEMS;
        initialized = 1;
    }
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    Factory* factory = getFactory();

    printf("Singleton Items: ");
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->items[i]);
    }
    printf("\n");

    printf("Factory Products:\n");
    for (int i = 0; i < factory->count; i++) {
        ((void (*)(void))factory->products[i]->print)("Product %d\n", i);
    }

    for (int i = 0; i < factory->count; i++) {
        free(factory->products[i]);
    }

    return 0;
}