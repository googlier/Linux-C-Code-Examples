#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Random value between 0 and 99
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create) (void);
} Factory;

typedef struct {
    void (*doSomething) (void);
} Product;

void productDoSomething(void) {
    printf("Product is doing something\n");
}

Product* createProduct(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->doSomething = productDoSomething;
    return product;
}

Factory factory = {createProduct};

// Command Pattern
typedef struct {
    void (*execute) (void);
} Command;

void executeCommand(void) {
    printf("Command executed\n");
}

Command command = {executeCommand};

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Product* product = factory.create();
    product->doSomething();

    command.execute();

    free(product);

    return 0;
}