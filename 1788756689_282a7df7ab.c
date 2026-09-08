#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* objectArray[MAX_OBJECTS];
int objectCount = 0;

Object* createObject() {
    if (objectCount >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = rand() % 100;
    objectArray[objectCount++] = obj;
    return obj;
}

Object* getObject(int index) {
    if (index < 0 || index >= objectCount) {
        return NULL;
    }
    return objectArray[index];
}

void destroyObject(int index) {
    if (index < 0 || index >= objectCount) {
        return;
    }
    Object* obj = objectArray[index];
    free(obj);
    objectArray[index] = NULL;
    objectCount--;
}

// Problem: Implement a function that creates, retrieves, and destroys random objects using the Singleton pattern

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        Object* obj = createObject();
        if (obj != NULL) {
            printf("Object created with value: %d\n", obj->value);
        } else {
            printf("Failed to create object\n");
        }
    }

    for (int i = 0; i < 3; i++) {
        int index = rand() % objectCount;
        Object* obj = getObject(index);
        if (obj != NULL) {
            printf("Retrieved object with value: %d\n", obj->value);
        } else {
            printf("Failed to retrieve object\n");
        }
    }

    for (int i = 0; i < 2; i++) {
        int index = rand() % objectCount;
        destroyObject(index);
        printf("Object destroyed\n");
    }

    for (int i = 0; i < objectCount; i++) {
        Object* obj = getObject(i);
        if (obj != NULL) {
            printf("Remaining object with value: %d\n", obj->value);
        } else {
            printf("No remaining objects\n");
        }
    }

    return 0;
}