#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* objects[MAX_OBJECTS] = {0};
int object_count = 0;

Object* get_object(int value) {
    if (object_count >= MAX_OBJECTS) {
        printf("Max objects reached\n");
        return NULL;
    }

    Object* obj = (Object*)malloc(sizeof(Object));
    if (!obj) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    obj->value = value;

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
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Object* obj = get_object(rand() % 100);
        if (obj) {
            printf("Object created with value: %d\n", obj->value);
        }
    }

    free_objects();

    return 0;
}