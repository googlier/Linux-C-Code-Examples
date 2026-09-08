#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

typedef struct {
    Object* objects[MAX_OBJECTS];
    int count;
} ObjectManager;

ObjectManager* ObjectManagerInstance() {
    static ObjectManager* instance = NULL;
    if (instance == NULL) {
        instance = (ObjectManager*)malloc(sizeof(ObjectManager));
        instance->count = 0;
    }
    return instance;
}

Object* CreateObject(int data) {
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    return obj;
}

Object* GetObject(int data) {
    ObjectManager* manager = ObjectManagerInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->objects[i]->data == data) {
            return manager->objects[i];
        }
    }
    return NULL;
}

void AddObject(Object* obj) {
    ObjectManager* manager = ObjectManagerInstance();
    if (manager->count < MAX_OBJECTS) {
        manager->objects[manager->count++] = obj;
    }
}

void DestroyObject(Object* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;

    Object* obj = GetObject(num);
    if (obj == NULL) {
        obj = CreateObject(num);
        AddObject(obj);
    }

    printf("Object data: %d\n", obj->data);

    DestroyObject(obj);

    return 0;
}