#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 100

typedef struct {
    int data;
} Object;

Object* object_instances[MAX_OBJECTS];
int object_count = 0;

Object* get_object_instance(int data) {
    for (int i = 0; i < object_count; i++) {
        if (object_instances[i]->data == data) {
            return object_instances[i];
        }
    }
    if (object_count >= MAX_OBJECTS) {
        fprintf(stderr, "Too many objects\n");
        exit(EXIT_FAILURE);
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    object_instances[object_count++] = obj;
    return obj;
}

void release_object_instances() {
    for (int i = 0; i < object_count; i++) {
        free(object_instances[i]);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        int data = rand() % 100;
        Object* obj = get_object_instance(data);
        printf("Object with data %d\n", obj->data);
    }
    release_object_instances();
    return 0;
}