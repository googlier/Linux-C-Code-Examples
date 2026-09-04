#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Object;

Object objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object() {
    if (object_count < MAX_OBJECTS) {
        Object* obj = &objects[object_count++];
        obj->data = rand();
        obj->used = 1;
        return obj;
    }
    return NULL;
}

void release_object(Object* obj) {
    if (obj && obj->used) {
        obj->used = 0;
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = get_object();
    Object* obj2 = get_object();
    Object* obj3 = get_object();

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    printf("Object 3 data: %d\n", obj3->data);

    release_object(obj1);
    release_object(obj2);

    obj1 = get_object();
    if (obj1) {
        printf("New Object 1 data: %d\n", obj1->data);
    } else {
        printf("No more objects available\n");
    }

    return 0;
}