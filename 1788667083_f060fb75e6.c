#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory design pattern implementation
typedef struct {
    int (*create)(int);
} Factory;

int createProduct(int value) {
    return value;
}

Factory factory = {createProduct};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int product = factory.create(singleton->data);
    printf("Product: %d\n", product);
    return 0;
}