#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

Object* objectPool[MAX_OBJECTS];
int objectCount = 0;

Object* createObject(int id, int value) {
    if (objectCount >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    obj->value = value;
    objectPool[objectCount++] = obj;
    return obj;
}

Object* getObject(int id) {
    for (int i = 0; i < objectCount; i++) {
        if (objectPool[i]->id == id) {
            return objectPool[i];
        }
    }
    return NULL;
}

void destroyObjectPool() {
    for (int i = 0; i < objectCount; i++) {
        free(objectPool[i]);
    }
    objectCount = 0;
}

// Problem: Generate 10 random numbers and store them in an array using Singleton design pattern

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Object* obj = createObject(i, rand() % 100);
        if (obj != NULL) {
            printf("Object %d created with value %d\n", obj->id, obj->value);
        } else {
            printf("Object creation failed\n");
        }
    }

    for (int i = 0; i < 10; i++) {
        Object* obj = getObject(i);
        if (obj != NULL) {
            printf("Object %d value is %d\n", obj->id, obj->value);
        } else {
            printf("Object not found\n");
        }
    }

    destroyObjectPool();

    return 0;
}