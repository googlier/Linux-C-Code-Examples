#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(int value) {
    getInstance()->data = value;
}

int getData() {
    return getInstance()->data;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void*);
} Factory;

void createProductA(void* obj) {
    // Create Product A
    printf("Product A created\n");
}

void createProductB(void* obj) {
    // Create Product B
    printf("Product B created\n");
}

Factory* getFactory(char* type) {
    if (strcmp(type, "A") == 0) {
        static Factory factoryA = {createProductA};
        return &factoryA;
    } else if (strcmp(type, "B") == 0) {
        static Factory factoryB = {createProductB};
        return &factoryB;
    }
    return NULL;
}

int main() {
    // Singleton Pattern Example
    setData(42);
    printf("Singleton Data: %d\n", getData());

    // Factory Method Pattern Example
    Factory* factory = getFactory("A");
    if (factory != NULL) {
        factory->create(NULL);
    }

    factory = getFactory("B");
    if (factory != NULL) {
        factory->create(NULL);
    }

    return 0;
}