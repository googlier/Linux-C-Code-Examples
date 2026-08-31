#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

typedef struct {
    Object *objects[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance->objects[i] = NULL;
        }
    }
    return instance;
}

Object* createObject(int data) {
    Object *obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    return obj;
}

void addObject(Object *obj) {
    Singleton *instance = getSingletonInstance();
    if (instance->count < MAX_OBJECTS) {
        instance->objects[instance->count++] = obj;
    } else {
        printf("Singleton limit reached\n");
    }
}

void printObjects() {
    Singleton *instance = getSingletonInstance();
    printf("Objects in Singleton:\n");
    for (int i = 0; i < instance->count; i++) {
        printf("Object %d: Data = %d\n", i, instance->objects[i]->data);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        Object *obj = createObject(rand() % 100);
        addObject(obj);
    }
    printObjects();
    return 0;
}