#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Singleton;

Singleton* instances[MAX_OBJECTS] = {NULL};

Singleton* Singleton_getInstance() {
    static int instanceCount = 0;
    int index = instanceCount % MAX_OBJECTS;
    if (instances[index] == NULL) {
        instances[index] = (Singleton*)malloc(sizeof(Singleton));
        instances[index]->data = rand() % 100;
        instances[index]->used = 1;
    }
    instanceCount++;
    return instances[index];
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory* factory = (Factory*)malloc(sizeof(Factory));
factory->createInstance = Singleton_getInstance;

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* obj1 = factory->createInstance();
    Singleton* obj2 = factory->createInstance();
    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);

    // Using Factory
    for (int i = 0; i < 5; i++) {
        Singleton* obj = factory->createInstance();
        printf("Object %d data: %d\n", i + 1, obj->data);
    }

    return 0;
}