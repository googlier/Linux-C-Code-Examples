#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object *objects[MAX_OBJECTS];
int object_count = 0;

Object* create_object(int data) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    objects[object_count++] = obj;
    return obj;
}

Object* get_object(int index) {
    if (index < 0 || index >= object_count) {
        return NULL;
    }
    return objects[index];
}

void destroy_object(Object* obj) {
    if (obj) {
        free(obj);
        for (int i = 0; i < object_count; i++) {
            if (objects[i] == obj) {
                objects[i] = objects[--object_count];
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        int data = rand() % 100;
        Object* obj = create_object(data);
        if (obj) {
            printf("Created object with data: %d\n", obj->data);
        }
    }

    for (int i = 0; i < 3; i++) {
        int index = rand() % object_count;
        Object* obj = get_object(index);
        if (obj) {
            printf("Retrieved object with data: %d\n", obj->data);
        }
    }

    for (int i = 0; i < object_count; i++) {
        Object* obj = objects[i];
        if (obj) {
            destroy_object(obj);
        }
    }

    return 0;
}