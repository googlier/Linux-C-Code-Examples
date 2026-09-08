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

Object* getObject(int data) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->data == data) {
            return objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        Object *new_object = (Object*)malloc(sizeof(Object));
        new_object->data = data;
        objects[object_count++] = new_object;
        return new_object;
    }
    return NULL;
}

void freeObjects() {
    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }
    object_count = 0;
}

int main() {
    srand(time(NULL));

    int random_data = rand() % 100;
    Object *obj = getObject(random_data);

    if (obj == NULL) {
        printf("Object creation failed\n");
    } else {
        printf("Object data: %d\n", obj->data);
    }

    freeObjects();

    return 0;
}