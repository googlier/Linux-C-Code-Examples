#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_count = 0;

Object* create_object(int id) {
    Object* obj = (Object*)malloc(sizeof(Object));
    if (obj != NULL) {
        obj->id = id;
    }
    return obj;
}

Object* get_object() {
    if (pool_count > 0) {
        Object* obj = object_pool[--pool_count];
        object_pool[pool_count] = NULL;
        return obj;
    } else {
        return create_object(rand() % 100);
    }
}

void release_object(Object* obj) {
    if (pool_count < MAX_OBJECTS) {
        object_pool[pool_count++] = obj;
    } else {
        free(obj);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Object* obj = get_object();
        printf("Object ID: %d\n", obj->id);
        release_object(obj);
    }

    for (int i = 0; i < pool_count; i++) {
        free(object_pool[i]);
    }

    return 0;
}