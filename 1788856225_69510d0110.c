#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object() {
    if (object_count >= MAX_OBJECTS) {
        return NULL; // No more objects can be created
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = rand() % 100;
    objects[object_count++] = obj;
    return obj;
}

void free_objects() {
    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }
    object_count = 0;
}

int main() {
    srand(time(0));

    Object* obj1 = get_object();
    Object* obj2 = get_object();

    if (obj1 != NULL && obj2 != NULL) {
        printf("Object 1 data: %d\n", obj1->data);
        printf("Object 2 data: %d\n", obj2->data);
    } else {
        printf("Failed to create objects\n");
    }

    free_objects();

    return 0;
}