#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
    int used;
} Object;

Object objects[MAX_OBJECTS];

Object* getObject(int id) {
    if (id < 0 || id >= MAX_OBJECTS || objects[id].used) {
        return NULL;
    }
    objects[id].used = 1;
    return &objects[id];
}

void releaseObject(Object* obj) {
    if (obj != NULL) {
        obj->used = 0;
    }
}

int main() {
    srand(time(NULL));

    // Initialize objects
    for (int i = 0; i < MAX_OBJECTS; i++) {
        objects[i].value = rand() % 100;
        objects[i].used = 0;
    }

    // Get and release random objects
    for (int i = 0; i < 15; i++) {
        int id = rand() % MAX_OBJECTS;
        Object* obj = getObject(id);
        if (obj != NULL) {
            printf("Object %d value: %d\n", id, obj->value);
            releaseObject(obj);
        } else {
            printf("Failed to get object %d\n", id);
        }
    }

    return 0;
}