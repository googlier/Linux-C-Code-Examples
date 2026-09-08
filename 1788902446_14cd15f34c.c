#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 100

typedef struct {
    int id;
    char name[50];
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    return NULL;
}

Object* create_object(int id, char* name) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    strcpy(obj->name, name);
    object_pool[object_count++] = obj;
    return obj;
}

void destroy_object_pool() {
    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }
    object_count = 0;
}

// Problem: Generate a random number and find an object in the pool with an id equal to that number

int main() {
    srand(time(NULL));

    // Initialize object pool
    create_object(1, "Object 1");
    create_object(2, "Object 2");
    create_object(3, "Object 3");

    // Generate a random number
    int random_id = rand() % object_count + 1;

    // Find object with random id
    Object* found_object = get_object(random_id);

    if (found_object) {
        printf("Found object with id %d: %s\n", found_object->id, found_object->name);
    } else {
        printf("Object with id %d not found\n", random_id);
    }

    // Clean up
    destroy_object_pool();

    return 0;
}