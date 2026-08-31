#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject() {
    if (poolIndex < MAX_OBJECTS) {
        objectPool[poolIndex] = (Object*)malloc(sizeof(Object));
        objectPool[poolIndex]->id = poolIndex;
        poolIndex++;
        return objectPool[poolIndex - 1];
    } else {
        return NULL; // Pool is full
    }
}

void releaseObject(Object* obj) {
    for (int i = 0; i < poolIndex; i++) {
        if (objectPool[i] == obj) {
            free(objectPool[i]);
            objectPool[i] = NULL;
            for (int j = i; j < poolIndex - 1; j++) {
                objectPool[j] = objectPool[j + 1];
            }
            poolIndex--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Object* obj = getObject();
        if (obj != NULL) {
            printf("Object ID: %d\n", obj->id);
            releaseObject(obj);
        } else {
            printf("Object pool is full\n");
        }
    }

    return 0;
}