#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100
typedef struct {
    int data;
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    int id = rand() % MAX_OBJECTS;
    if (instances[id].id == 0) {
        instances[id].id = id;
        instances[id].data = rand();
    }
    return &instances[id];
}

// Factory Method Pattern
typedef struct {
    int (*create)();
} FactoryMethod;

FactoryMethod* createFactoryMethod() {
    static FactoryMethod factoryMethod;
    factoryMethod.create = getInstance;
    return &factoryMethod;
}

int main() {
    srand(time(NULL));
    FactoryMethod* factoryMethod = createFactoryMethod();
    Singleton* singleton = factoryMethod->create();
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}