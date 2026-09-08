#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int id;
    int value;
} Object;

Object *ObjectPool[MAX_OBJECTS];
int poolSize = 0;

Object* getObject(int id) {
    for (int i = 0; i < poolSize; i++) {
        if (ObjectPool[i]->id == id) {
            return ObjectPool[i];
        }
    }
    if (poolSize < MAX_OBJECTS) {
        Object *newObj = (Object*)malloc(sizeof(Object));
        newObj->id = id;
        newObj->value = rand() % 100;
        ObjectPool[poolSize++] = newObj;
        return newObj;
    }
    return NULL;
}

void freeAllObjects() {
    for (int i = 0; i < poolSize; i++) {
        free(ObjectPool[i]);
    }
    poolSize = 0;
}

int main() {
    srand(time(0));

    // Create some objects using the Singleton pattern
    for (int i = 0; i < 15; i++) {
        Object *obj = getObject(rand() % 5);
        if (obj != NULL) {
            printf("Object %d with value %d\n", obj->id, obj->value);
        } else {
            printf("No object available for id %d\n", rand() % 5);
        }
    }

    // Free all objects
    freeAllObjects();

    return 0;
}