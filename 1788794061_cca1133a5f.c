#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject(int id) {
    if (poolIndex >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }

    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    obj->data = rand() % 100; // Random data
    objectPool[poolIndex++] = obj;
    return obj;
}

// Factory Method Pattern
typedef Object* (*ObjectFactory)(int);

void registerFactory(ObjectFactory factory) {
    // Registration logic here (not implemented for simplicity)
}

Object* createObject(int id) {
    static ObjectFactory factories[10] = {0}; // Assuming max 10 types of objects
    int type = rand() % 10; // Randomly choose a type

    if (!factories[type]) {
        factories[type] = getObject;
    }

    return factories[type](id);
}

int main() {
    srand(time(NULL));

    registerFactory(getObject); // Simulating registration

    Object* obj = createObject(1);
    if (obj) {
        printf("Object ID: %d, Data: %d\n", obj->id, obj->data);
    }

    // Cleanup
    for (int i = 0; i < poolIndex; i++) {
        free(objectPool[i]);
    }

    return 0;
}