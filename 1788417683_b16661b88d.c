#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int data;
    int id;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* create_object(int data) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    obj->id = object_count;
    objects[object_count++] = obj;
    return obj;
}

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->id == id) {
            return objects[i];
        }
    }
    return NULL;
}

void free_objects() {
    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }
    object_count = 0;
}

// Main Function
int main() {
    Object* obj1 = create_object(10);
    Object* obj2 = get_object(0);
    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    free_objects();
    return 0;
}