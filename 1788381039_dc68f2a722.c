#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 10

typedef struct {
    int id;
    char data[256];
} Object;

typedef struct {
    Object* objects[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        if (singletonInstance == NULL) {
            return NULL;
        }
        singletonInstance->count = 0;
    }
    return singletonInstance;
}

Object* createObject(int id) {
    if (getInstance()->count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    if (obj == NULL) {
        return NULL;
    }
    obj->id = id;
    snprintf(obj->data, 256, "Object %d", id);
    getInstance()->objects[getInstance()->count++] = obj;
    return obj;
}

void printObjects() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("Object %d: %s\n", instance->objects[i]->id, instance->objects[i]->data);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        Object* obj = createObject(rand() % 100);
        if (obj == NULL) {
            printf("Failed to create object %d\n", i);
        }
    }
    printObjects();
    return 0;
}