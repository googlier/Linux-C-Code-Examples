#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object() {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = rand() % 100;
    objects[object_count++] = obj;
    return obj;
}

void release_object(Object* obj) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i] == obj) {
            free(obj);
            objects[i] = NULL;
            object_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        Object* obj = get_object();
        if (obj != NULL) {
            printf("Object data: %d\n", obj->data);
        } else {
            printf("No more objects available\n");
        }
    }

    for (int i = 0; i < object_count; i++) {
        if (objects[i] != NULL) {
            release_object(objects[i]);
        }
    }

    return 0;
}