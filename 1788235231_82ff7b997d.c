#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

typedef struct {
    Object *objects[MAX_OBJECTS];
    int count;
} ObjectManager;

ObjectManager* get_object_manager() {
    static ObjectManager *instance = NULL;
    if (instance == NULL) {
        instance = (ObjectManager*)malloc(sizeof(ObjectManager));
        instance->count = 0;
    }
    return instance;
}

Object* create_object(int data) {
    ObjectManager *manager = get_object_manager();
    if (manager->count >= MAX_OBJECTS) {
        printf("Cannot create more objects\n");
        return NULL;
    }
    Object *obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    manager->objects[manager->count++] = obj;
    return obj;
}

void destroy_object(Object *obj) {
    ObjectManager *manager = get_object_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->objects[i] == obj) {
            free(obj);
            for (int j = i; j < manager->count - 1; j++) {
                manager->objects[j] = manager->objects[j + 1];
            }
            manager->count--;
            return;
        }
    }
}

// Problem: Generate a random number between 1 and 100, create an object with that data, and destroy it after 5 seconds

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    Object *obj = create_object(random_number);
    printf("Object created with data: %d\n", obj->data);
    sleep(5);
    destroy_object(obj);
    printf("Object destroyed\n");
    return 0;
}