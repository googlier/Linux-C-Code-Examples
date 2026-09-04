#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject(int value) {
    if (poolIndex >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    objectPool[poolIndex] = (Object*)malloc(sizeof(Object));
    objectPool[poolIndex]->value = value;
    return objectPool[poolIndex++];
}

void releaseObject(Object* obj) {
    for (int i = 0; i < poolIndex; i++) {
        if (objectPool[i] == obj) {
            free(obj);
            objectPool[i] = NULL;
            return;
        }
    }
    printf("Object not found in pool\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        Object* obj = getObject(rand() % 100);
        if (obj != NULL) {
            printf("Object created with value: %d\n", obj->value);
        }
    }

    for (int i = 0; i < poolIndex; i++) {
        if (objectPool[i] != NULL) {
            releaseObject(objectPool[i]);
        }
    }

    return 0;
}