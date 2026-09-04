#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Factory productFactory[] = { {createProductA}, {createProductB} };

void (*createProduct(int type))() {
    return productFactory[type].create;
}

int main() {
    srand(time(NULL));
    
    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    
    // Factory Pattern Usage
    int type = rand() % 2;
    createProduct(type)();

    return 0;
}