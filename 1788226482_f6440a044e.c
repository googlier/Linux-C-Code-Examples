#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

typedef struct {
    Object* objects[MAX_OBJECTS];
    int count;
} ObjectManager;

ObjectManager* get_object_manager() {
    static ObjectManager manager = {{NULL}, 0};
    return &manager;
}

Object* create_object() {
    ObjectManager* manager = get_object_manager();
    if (manager->count >= MAX_OBJECTS) {
        printf("Cannot create more objects\n");
        return NULL;
    }
    Object* obj = malloc(sizeof(Object));
    if (obj == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    obj->id = rand() % 100;
    manager->objects[manager->count++] = obj;
    return obj;
}

void destroy_object(Object* obj) {
    ObjectManager* manager = get_object_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->objects[i] == obj) {
            free(obj);
            manager->objects[i] = manager->objects[--manager->count];
            break;
        }
    }
}

// Problem: Generate a random number between 1 and 100 and print it to the console

int main() {
    srand(time(NULL));
    Object* obj = create_object();
    if (obj != NULL) {
        printf("Random number: %d\n", obj->id);
        destroy_object(obj);
    }
    return 0;
}