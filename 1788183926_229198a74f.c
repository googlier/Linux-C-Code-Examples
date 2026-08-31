#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* objectPool[MAX_OBJECTS] = {NULL};
int poolIndex = 0;

Object* getObject() {
    if (poolIndex < MAX_OBJECTS) {
        if (objectPool[poolIndex] == NULL) {
            objectPool[poolIndex] = (Object*)malloc(sizeof(Object));
            objectPool[poolIndex]->data = rand() % 100;
        }
        return objectPool[poolIndex++];
    }
    return NULL;
}

void freeObject(Object* obj) {
    if (obj != NULL) {
        free(obj);
        objectPool[--poolIndex] = NULL;
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = getObject();
    Object* obj2 = getObject();

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);

    freeObject(obj1);
    freeObject(obj2);

    return 0;
}