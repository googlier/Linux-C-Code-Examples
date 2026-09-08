#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_OBJECTS 10
typedef struct {
    int data;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject() {
    if (poolIndex < MAX_OBJECTS) {
        return objectPool[poolIndex++];
    }
    return NULL;
}

void returnObject(Object* obj) {
    if (obj >= objectPool[0] && obj < objectPool[MAX_OBJECTS]) {
        obj->data = 0;
        poolIndex--;
    }
}

// Problem: Generate and sort a list of random numbers using the singleton pattern

int main() {
    srand(time(0));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        objectPool[i] = (Object*)malloc(sizeof(Object));
        objectPool[i]->data = rand() % 100;
    }

    Object* sorted[MAX_OBJECTS];
    for (int i = 0; i < MAX_OBJECTS; i++) {
        sorted[i] = getObject();
    }

    for (int i = 0; i < MAX_OBJECTS - 1; i++) {
        for (int j = i + 1; j < MAX_OBJECTS; j++) {
            if (sorted[i]->data > sorted[j]->data) {
                Object* temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

    printf("Sorted numbers: ");
    for (int i = 0; i < MAX_OBJECTS; i++) {
        printf("%d ", sorted[i]->data);
        returnObject(sorted[i]);
    }
    printf("\n");

    for (int i = 0; i < MAX_OBJECTS; i++) {
        free(objectPool[i]);
    }

    return 0;
}