#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
    char name[20];
} Object;

Object* objectPool[MAX_OBJECTS];
int nextId = 0;

Object* getObject() {
    if (nextId >= MAX_OBJECTS) {
        printf("No more objects available in pool.\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = nextId++;
    snprintf(obj->name, sizeof(obj->name), "Object%d", obj->id);
    objectPool[obj->id] = obj;
    return obj;
}

void freeObject(Object* obj) {
    if (obj == NULL) {
        printf("Object is NULL.\n");
        return;
    }
    free(obj);
    objectPool[obj->id] = NULL;
}

void releaseAllObjects() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objectPool[i] != NULL) {
            freeObject(objectPool[i]);
        }
    }
}

int main() {
    srand(time(NULL));

    // Create and use objects from the pool
    for (int i = 0; i < 7; i++) {
        Object* obj = getObject();
        if (obj != NULL) {
            printf("Created object: ID %d, Name %s\n", obj->id, obj->name);
        }
    }

    // Release all objects
    releaseAllObjects();

    return 0;
}