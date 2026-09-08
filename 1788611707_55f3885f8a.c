#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS] = {NULL};
int pool_index = 0;

Object* get_object() {
    if (pool_index < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = pool_index++;
        object_pool[obj->id] = obj;
        return obj;
    }
    return NULL;
}

void release_object(Object* obj) {
    if (obj != NULL && obj->id >= 0 && obj->id < MAX_OBJECTS) {
        free(obj);
        object_pool[obj->id] = NULL;
    }
}

// Problem: Implement a simple object pool using the Singleton Design Pattern to manage up to 5 objects.
// The pool should be able to allocate and deallocate objects.

int main() {
    srand(time(NULL));

    Object* obj1 = get_object();
    Object* obj2 = get_object();
    Object* obj3 = get_object();
    Object* obj4 = get_object();
    Object* obj5 = get_object();
    Object* obj6 = get_object();

    printf("Allocated objects: %p %p %p %p %p\n", obj1, obj2, obj3, obj4, obj5);
    printf("Attempt to allocate another object: %p\n", obj6);

    release_object(obj1);
    release_object(obj2);
    release_object(obj3);

    Object* obj7 = get_object();
    Object* obj8 = get_object();

    printf("Reallocated objects: %p %p\n", obj7, obj8);

    return 0;
}