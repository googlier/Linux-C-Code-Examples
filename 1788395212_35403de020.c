#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
    int value;
} Object;

typedef struct {
    Object *objects[MAX_OBJECTS];
    int count;
} ObjectManager;

ObjectManager *create_object_manager() {
    ObjectManager *manager = malloc(sizeof(ObjectManager));
    manager->count = 0;
    return manager;
}

Object* create_object(int value) {
    Object *obj = malloc(sizeof(Object));
    obj->id = rand() % 1000;
    obj->value = value;
    return obj;
}

void add_object(ObjectManager *manager, Object *obj) {
    if (manager->count < MAX_OBJECTS) {
        manager->objects[manager->count++] = obj;
    } else {
        printf("Manager is full\n");
    }
}

void print_objects(ObjectManager *manager) {
    for (int i = 0; i < manager->count; i++) {
        printf("Object ID: %d, Value: %d\n", manager->objects[i]->id, manager->objects[i]->value);
    }
}

void destroy_objects(ObjectManager *manager) {
    for (int i = 0; i < manager->count; i++) {
        free(manager->objects[i]);
    }
    free(manager);
}

int main() {
    srand(time(0));
    ObjectManager *manager = create_object_manager();

    for (int i = 0; i < 10; i++) {
        Object *obj = create_object(rand() % 100);
        add_object(manager, obj);
    }

    print_objects(manager);

    destroy_objects(manager);

    return 0;
}