#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int id;
    int data;
} SingletonObject;

static SingletonObject* objects[MAX_OBJECTS];
static int object_count = 0;

SingletonObject* get_object(int id) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    if (objects[id] == NULL) {
        objects[id] = (SingletonObject*)malloc(sizeof(SingletonObject));
        objects[id]->id = id;
        objects[id]->data = rand() % 100;
        object_count++;
    }
    return objects[id];
}

void free_objects() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objects[i] != NULL) {
            free(objects[i]);
            objects[i] = NULL;
        }
    }
    object_count = 0;
}

// Problem: Generate a list of unique random numbers and store them in a singleton object
int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        SingletonObject* obj = get_object(i);
        if (obj != NULL) {
            printf("Object ID: %d, Data: %d\n", obj->id, obj->data);
        } else {
            printf("Failed to create object\n");
        }
    }
    free_objects();
    return 0;
}