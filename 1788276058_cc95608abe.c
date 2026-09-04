#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
static int object_count = 0;
static void* objects[MAX_OBJECTS];

void* create_object(void* (*create_func)()) {
    if (object_count < MAX_OBJECTS) {
        objects[object_count++] = create_func();
        return objects[object_count - 1];
    }
    return NULL;
}

void destroy_object(void* obj) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i] == obj) {
            objects[i] = NULL;
            object_count--;
            break;
        }
    }
}

// Factory Design Pattern
typedef struct {
    int value;
} Object;

Object* create_object_factory(int value) {
    Object* obj = (Object*)malloc(sizeof(Object));
    if (obj) {
        obj->value = value;
    }
    return obj;
}

// Random Number Generator
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));

    Object* obj1 = (Object*)create_object(create_object_factory);
    obj1->value = random_number(1, 100);

    Object* obj2 = (Object*)create_object(create_object_factory);
    obj2->value = random_number(1, 100);

    printf("Object 1 value: %d\n", obj1->value);
    printf("Object 2 value: %d\n", obj2->value);

    destroy_object(obj1);
    destroy_object(obj2);

    return 0;
}