#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 5

typedef struct {
    int id;
    char name[20];
} Object;

Object* Object_get_instance(int id) {
    static Object* instances[MAX_OBJECTS] = {0};
    if (instances[id] == 0) {
        instances[id] = (Object*)malloc(sizeof(Object));
        instances[id]->id = id;
        sprintf(instances[id]->name, "Object %d", id);
    }
    return instances[id];
}

// Problem: Implement a function to print all object names

void print_all_objects() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        Object* obj = Object_get_instance(i);
        if (obj != 0) {
            printf("Object ID: %d, Name: %s\n", obj->id, obj->name);
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        Object_get_instance(i);
    }
    print_all_objects();
    return 0;
}