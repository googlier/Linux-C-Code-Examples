#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct Object {
    int id;
    struct Object* next;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* create_object() {
    if (object_count >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }

    Object* obj = (Object*)malloc(sizeof(Object));
    if (obj == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    obj->id = object_count;
    object_pool[object_count++] = obj;

    return obj;
}

Object* get_object(int id) {
    if (id < 0 || id >= object_count) {
        printf("Invalid object id\n");
        return NULL;
    }

    return object_pool[id];
}

void destroy_object(Object* obj) {
    if (obj == NULL) {
        printf("Object is NULL\n");
        return;
    }

    int id = obj->id;
    if (id < 0 || id >= object_count) {
        printf("Invalid object id\n");
        return;
    }

    free(obj);
    object_pool[id] = NULL;
    object_count--;
}

// Problem: Implement a program that creates a pool of objects using the Singleton design pattern.
// The program should allow creating, retrieving, and destroying objects from the pool.
// The maximum number of objects in the pool is defined by the constant MAX_OBJECTS.

int main() {
    srand(time(NULL));

    Object* obj1 = create_object();
    Object* obj2 = create_object();
    Object* obj3 = create_object();

    printf("Object 1 ID: %d\n", obj1->id);
    printf("Object 2 ID: %d\n", obj2->id);
    printf("Object 3 ID: %d\n", obj3->id);

    Object* retrieved_obj = get_object(1);
    if (retrieved_obj != NULL) {
        printf("Retrieved Object ID: %d\n", retrieved_obj->id);
    }

    destroy_object(obj1);
    destroy_object(obj2);
    destroy_object(obj3);

    return 0;
}