#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
}

// Factory Design Pattern
struct Product {
    void (*use)(void);
};

void productA(void) {
    printf("Using Product A\n");
}

void productB(void) {
    printf("Using Product B\n");
}

struct Product* createProduct(char type) {
    if (type == 'A') {
        return (struct Product*)malloc(sizeof(struct Product));
    } else if (type == 'B') {
        return (struct Product*)malloc(sizeof(struct Product));
    } else {
        return NULL;
    }
}

void useProduct(struct Product* product) {
    if (product != NULL) {
        product->use();
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Example
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Example
    char type = rand() % 2 ? 'A' : 'B';
    struct Product* product = createProduct(type);
    if (product != NULL) {
        product->use = type == 'A' ? productA : productB;
        useProduct(product);
        free(product);
    }

    return 0;
}