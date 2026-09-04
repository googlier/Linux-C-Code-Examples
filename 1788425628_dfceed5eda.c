#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int (*process)(int);
} Singleton;

Singleton* singleton_objects[MAX_OBJECTS];
int object_count = 0;

Singleton* get_singleton(int data) {
    for (int i = 0; i < object_count; i++) {
        if (singleton_objects[i]->data == data) {
            return singleton_objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        Singleton* new_obj = (Singleton*)malloc(sizeof(Singleton));
        new_obj->data = data;
        new_obj->process = NULL;
        singleton_objects[object_count++] = new_obj;
        return new_obj;
    }
    return NULL;
}

int process_data(int data) {
    return data * 2;
}

int main() {
    srand(time(NULL));

    // Create and use singleton objects
    for (int i = 0; i < 15; i++) {
        int data = rand() % 10;
        Singleton* obj = get_singleton(data);
        if (obj != NULL) {
            obj->process = &process_data;
            printf("Data: %d, Processed: %d\n", data, obj->process(data));
        } else {
            printf("Failed to get singleton for data %d\n", data);
        }
    }

    // Clean up
    for (int i = 0; i < object_count; i++) {
        free(singleton_objects[i]);
    }

    return 0;
}