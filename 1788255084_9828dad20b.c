#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
    int* (*getInstance)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        srand(time(0));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} FactoryMethod;

void createRandomArray() {
    Singleton* singleton = getInstance();
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

FactoryMethod* factoryMethod() {
    static FactoryMethod method;
    method.create = createRandomArray;
    return &method;
}

int main() {
    FactoryMethod* factory = factoryMethod();
    factory->create();
    return 0;
}