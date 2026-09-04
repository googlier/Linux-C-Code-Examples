#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int data) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->data == data) {
            return objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->data = data;
        objects[object_count++] = obj;
        return obj;
    }
    return NULL;
}

void destroy_objects() {
    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }
    object_count = 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int data = rand() % 20;
        Object* obj = get_object(data);
        if (obj) {
            printf("Object with data %d already exists\n", data);
        } else {
            printf("New object with data %d created\n", data);
        }
    }

    destroy_objects();
    return 0;
}