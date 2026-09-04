#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static Singleton* instancePtr = NULL;

    if (instancePtr == NULL) {
        instancePtr = &instance;
        instance.data = rand() % 100;
    }

    return instancePtr;
}

// Factory design pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Factory* createFactory(int choice) {
    if (choice == 1) {
        static Factory factoryA = { (Product*)malloc(sizeof(ConcreteProductA)) };
        return &factoryA;
    } else {
        static Factory factoryB = { (Product*)malloc(sizeof(ConcreteProductB)) };
        return &factoryB;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int choice = rand() % 2 + 1;
    Factory* factory = createFactory(choice);
    factory->createProduct()->use();

    return 0;
}