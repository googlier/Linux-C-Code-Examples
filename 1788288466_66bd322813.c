#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_size = 0;

Object* get_object() {
    if (pool_size == 0) {
        return NULL;
    }
    Object* obj = object_pool[--pool_size];
    return obj;
}

void release_object(Object* obj) {
    if (pool_size < MAX_OBJECTS) {
        object_pool[pool_size++] = obj;
    }
}

void initialize_pool() {
    srand(time(0));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = i;
        obj->value = rand() % 100;
        object_pool[i] = obj;
    }
    pool_size = MAX_OBJECTS;
}

void finalize_pool() {
    for (int i = 0; i < pool_size; i++) {
        free(object_pool[i]);
    }
    pool_size = 0;
}

int main() {
    initialize_pool();

    Object* obj = get_object();
    if (obj != NULL) {
        printf("Object ID: %d, Value: %d\n", obj->id, obj->value);
        release_object(obj);
    } else {
        printf("No object available in pool\n");
    }

    finalize_pool();
    return 0;
}