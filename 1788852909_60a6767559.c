#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject() {
    if (poolIndex >= MAX_OBJECTS) {
        printf("Object pool is full!\n");
        return NULL;
    }
    return objectPool[poolIndex++];
}

void releaseObject(Object* obj) {
    if (obj < objectPool || obj >= objectPool + MAX_OBJECTS) {
        printf("Invalid object!\n");
        return;
    }
    poolIndex--;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_OBJECTS; i++) {
        objectPool[i] = (Object*)malloc(sizeof(Object));
        objectPool[i]->data = rand() % 100;
    }

    Object* obj1 = getObject();
    if (obj1 != NULL) {
        printf("Object data: %d\n", obj1->data);
        releaseObject(obj1);
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        free(objectPool[i]);
    }

    return 0;
}