#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern Implementation
typedef void (*Operation)(int);

void operationA(int value) {
    printf("Operation A: %d\n", value);
}

void operationB(int value) {
    printf("Operation B: %d\n", value);
}

Operation chooseOperation(int choice) {
    if (choice == 1) {
        return operationA;
    } else {
        return operationB;
    }
}

// Factory Pattern Implementation
typedef struct Factory {
    Singleton* (*createInstance)(int);
    Operation (*chooseOperation)(int);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    factory->chooseOperation = chooseOperation;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    int value = rand() % 100;
    Singleton* singletonInstance = factory->createInstance(value);
    int choice = rand() % 2;
    Operation operation = factory->chooseOperation(choice);
    operation(singletonInstance->data);
    return 0;
}