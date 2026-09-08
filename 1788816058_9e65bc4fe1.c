#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createObject(int value) {
    return value;
}

Factory* getFactory() {
    static Factory factory = {createObject};
    return &factory;
}

int main() {
    srand(time(0));

    // Singleton Pattern
    Singleton* instance = getInstance();
    instance->data = rand() % SIZE;
    printf("Singleton Data: %d\n", instance->data);

    // Factory Pattern
    Factory* factory = getFactory();
    int object = factory->create(rand() % SIZE);
    printf("Factory Object: %d\n", object);

    return 0;
}