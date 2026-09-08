#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
    int value;
} Object;

Object* object_pool[MAX_OBJECTS] = {NULL};
int object_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = id;
        obj->value = rand() % 100;
        object_pool[object_count++] = obj;
        return obj;
    }
    return NULL;
}

void destroy_objects() {
    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }
    object_count = 0;
}

// Problem: Implement a function to find the maximum value of objects in the pool

int find_max_value() {
    int max = -1;
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]->value > max) {
            max = object_pool[i]->value;
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Object* obj = get_object(i);
        if (obj) {
            printf("Object %d: ID = %d, Value = %d\n", i, obj->id, obj->value);
        }
    }
    printf("Max Value: %d\n", find_max_value());
    destroy_objects();
    return 0;
}