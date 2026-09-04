#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
typedef struct {
    int data;
} Object;

Object* objectPool[MAX_OBJECTS] = {NULL};
int poolIndex = 0;

Object* getObject(int data) {
    if (poolIndex < MAX_OBJECTS) {
        objectPool[poolIndex] = (Object*)malloc(sizeof(Object));
        objectPool[poolIndex]->data = data;
        poolIndex++;
        return objectPool[poolIndex - 1];
    } else {
        printf("Object pool is full\n");
        return NULL;
    }
}

void freeObject(Object* obj) {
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
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        Object* obj = getObject(rand() % 100);
        if (obj != NULL) {
            printf("Object created with data: %d\n", obj->data);
        }
    }

    for (int i = 0; i < poolIndex; i++) {
        freeObject(objectPool[i]);
    }

    return 0;
}