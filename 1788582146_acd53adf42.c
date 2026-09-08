#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* create_object(int id, int data) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    obj->data = data;
    object_pool[object_count++] = obj;
    return obj;
}

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    return NULL;
}

void destroy_object_pool() {
    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }
    object_count = 0;
}

int main() {
    srand(time(NULL));
    int random_id = rand() % 100;
    int random_data = rand() % 1000;

    Object* obj = create_object(random_id, random_data);
    if (obj != NULL) {
        printf("Object created with ID: %d and Data: %d\n", obj->id, obj->data);
    } else {
        printf("Failed to create object\n");
    }

    Object* fetched_obj = get_object(random_id);
    if (fetched_obj != NULL) {
        printf("Fetched Object with ID: %d and Data: %d\n", fetched_obj->id, fetched_obj->data);
    } else {
        printf("Failed to fetch object\n");
    }

    destroy_object_pool();

    return 0;
}