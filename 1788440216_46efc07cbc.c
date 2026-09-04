#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    char* data;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject(int id) {
    if (poolIndex < MAX_OBJECTS) {
        objectPool[poolIndex] = (Object*)malloc(sizeof(Object));
        objectPool[poolIndex]->id = id;
        objectPool[poolIndex]->data = (char*)malloc(50);
        sprintf(objectPool[poolIndex]->data, "Object %d", id);
        poolIndex++;
    }
    return objectPool[id];
}

// Problem: Generate a program that randomly creates and retrieves objects using a Singleton pattern

int main() {
    srand(time(NULL));

    int ids[] = {1, 2, 3, 4, 5};
    int numObjects = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < numObjects; i++) {
        Object* obj = getObject(ids[i]);
        printf("Object ID: %d, Data: %s\n", obj->id, obj->data);
    }

    // Clean up
    for (int i = 0; i < poolIndex; i++) {
        free(objectPool[i]->data);
        free(objectPool[i]);
    }

    return 0;
}