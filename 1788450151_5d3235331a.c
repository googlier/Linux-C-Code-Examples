#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

static Object* objects[MAX_OBJECTS] = {0};
static int object_count = 0;

Object* GetObject(int value) {
    for (int i = 0; i < object_count; ++i) {
        if (objects[i]->value == value) {
            return objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        objects[object_count] = (Object*)malloc(sizeof(Object));
        objects[object_count]->value = value;
        ++object_count;
        return objects[object_count - 1];
    }
    return NULL;
}

void FreeObjects() {
    for (int i = 0; i < object_count; ++i) {
        free(objects[i]);
    }
    object_count = 0;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Object* obj = GetObject(random_value);
    if (obj) {
        printf("Object with value %d already exists\n", obj->value);
    } else {
        printf("Object with value %d created\n", random_value);
    }

    FreeObjects();
    return 0;
}