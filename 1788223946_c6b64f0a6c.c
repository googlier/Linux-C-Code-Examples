#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int id;
} Object;

Object* objectPool[MAX_OBJECTS] = {NULL};
int poolIndex = 0;

Object* getObject() {
    if (poolIndex < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = poolIndex++;
        obj->data = rand() % 100;
        return obj;
    } else {
        return NULL;
    }
}

void releaseObject(Object* obj) {
    if (obj->id >= 0 && obj->id < MAX_OBJECTS) {
        free(obj);
        objectPool[obj->id] = NULL;
    }
}

// Problem: Implement a function to find the object with the maximum data value in the object pool
Object* findMaxObject() {
    Object* maxObj = NULL;
    for (int i = 0; i < poolIndex; i++) {
        if (objectPool[i] != NULL) {
            if (maxObj == NULL || objectPool[i]->data > maxObj->data) {
                maxObj = objectPool[i];
            }
        }
    }
    return maxObj;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        Object* obj = getObject();
        if (obj != NULL) {
            objectPool[obj->id] = obj;
            printf("Created object with id %d and data %d\n", obj->id, obj->data);
        } else {
            printf("Object pool is full\n");
        }
    }

    Object* maxObj = findMaxObject();
    if (maxObj != NULL) {
        printf("Object with maximum data value: id %d, data %d\n", maxObj->id, maxObj->data);
    } else {
        printf("No objects in the pool\n");
    }

    for (int i = 0; i < poolIndex; i++) {
        releaseObject(objectPool[i]);
    }

    return 0;
}