#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
    int id;
} Object;

typedef struct {
    Object* objects[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
    }
    return instance;
}

Object* createObject(int data) {
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    obj->id = rand() % MAX_OBJECTS;
    return obj;
}

void addObject(Object* obj) {
    Singleton* instance = getSingletonInstance();
    if (instance->count < MAX_OBJECTS) {
        instance->objects[instance->count++] = obj;
    }
}

void printObjects() {
    Singleton* instance = getSingletonInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("Object ID: %d, Data: %d\n", instance->objects[i]->id, instance->objects[i]->data);
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        Object* obj = createObject(rand() % 100);
        addObject(obj);
    }
    printObjects();
    return 0;
}