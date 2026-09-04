#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->id == id) {
            return objects[i];
        }
    }
    return NULL;
}

Object* create_object(int id) {
    if (object_count >= MAX_OBJECTS) {
        printf("Maximum number of objects reached\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    objects[object_count++] = obj;
    return obj;
}

// Problem: Implement a function to find the object with the maximum id
Object* find_max_id_object() {
    if (object_count == 0) {
        printf("No objects available\n");
        return NULL;
    }
    Object* max_obj = objects[0];
    for (int i = 1; i < object_count; i++) {
        if (objects[i]->id > max_obj->id) {
            max_obj = objects[i];
        }
    }
    return max_obj;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        if (get_object(id) == NULL) {
            create_object(id);
        }
    }

    Object* max_id_obj = find_max_id_object();
    if (max_id_obj != NULL) {
        printf("Object with maximum id: %d\n", max_id_obj->id);
    }

    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }

    return 0;
}