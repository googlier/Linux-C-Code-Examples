#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

typedef struct {
    Object *objects[MAX_OBJECTS];
    int count;
} Singleton;

Singleton *singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->count = 0;
    }
    return singleton_instance;
}

Object* create_object(int data) {
    Object *obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    return obj;
}

void add_object_to_singleton(Object *obj) {
    Singleton *singleton = get_singleton_instance();
    if (singleton->count < MAX_OBJECTS) {
        singleton->objects[singleton->count++] = obj;
    }
}

void print_all_objects() {
    Singleton *singleton = get_singleton_instance();
    for (int i = 0; i < singleton->count; i++) {
        printf("Object %d: %d\n", i, singleton->objects[i]->data);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Object *obj = create_object(rand() % 100);
        add_object_to_singleton(obj);
    }

    print_all_objects();

    // Clean up
    Singleton *singleton = get_singleton_instance();
    for (int i = 0; i < singleton->count; i++) {
        free(singleton->objects[i]);
    }
    free(singleton);

    return 0;
}