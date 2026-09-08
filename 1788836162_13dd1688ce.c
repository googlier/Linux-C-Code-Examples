#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* get_object() {
    if (pool_index >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = pool_index;
    object_pool[pool_index++] = obj;
    return obj;
}

void release_object(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            object_pool[i] = NULL;
            free(obj);
            return;
        }
    }
    printf("Object not found in pool\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Object* obj = get_object();
        if (obj) {
            printf("Got object with ID: %d\n", obj->id);
        } else {
            printf("Failed to get object\n");
        }
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (object_pool[i]) {
            release_object(object_pool[i]);
        }
    }

    return 0;
}